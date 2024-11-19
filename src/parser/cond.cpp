#include "ast.h"
#include "tipos.h"
#include "symbols.h"
#include "tokens.h"

#include <vector>
#include <memory>
using std::vector;
using std::unique_ptr;
using std::make_unique;

#include "parser.h"
#include "diagnostics/parser.h"
using namespace parse_diag;

// Processa uma estrutura condicional 'se-senão'
std::unique_ptr<Stmt> Parser::se() {
    Tipo_primitivo cond_t;
    bool ok = true;
    unique_ptr<Expr> cond = nullptr;
    unique_ptr<Stmt> else_body = nullptr;

    Loc loc = current_tok_.loc;
    advance_token(); // consome palavra-chave 'se'
    // Produção de erro: condição ausente
    if(current_tok_.tipo == TOK_OPEN_CURLY) {
        loc.extend_to(current_tok_.loc);
        report<unique_err>(loc, "condição ausente no 'se'");
        ok = false;
    } else {
        // Processa a condição
        loc = current_tok_.loc;
        cond = expression(cond_t);
        if(cond == nullptr) ok = false;
        loc.extend_to(current_tok_.loc);

        // O tipo da condição deve ser sempre lógico
        if(ok && cond_t != TIPO_LOGICO) {
            report<unexpected_type>(loc, cond_t, TIPO_LOGICO);
            ok = false;
        }
    }
    auto body = block();
    if(body == nullptr) ok = false;
    sync(); // pode ser que um erro tenha ocorrido no corpo
    // Se não houver uma cláusula senão, esse é o fim
    if(current_tok_.tipo != TOK_SENAO) {
        if(!ok) return nullptr;
        return make_unique<Se>(std::move(cond), std::move(body), nullptr);
    }

    advance_token(); // consome 'senão'
    // Duas possibilidades: senão simples ou senão se
    switch(current_tok_.tipo) {
        case TOK_OPEN_CURLY:
            // Senão simples, seguido por um bloco
            else_body = block();
            break;
        case TOK_SE:
            // Senão se (recursividade, yes!)
            else_body = se();
            break;
        default:
            report_syntax<unexpected_element>(current_tok_,
                    "um bloco ou um 'se' seguido por uma condição");
            return nullptr;
    }
    if(else_body == nullptr || !ok) return nullptr;
    return make_unique<Se>(std::move(cond), std::move(body),
            std::move(else_body));
}

// Processa um caso em uma estrutura de escolha-caso
std::unique_ptr<Caso> Parser::caso(Tipo_primitivo control_t) {
    bool ok = true, is_caso;
    unique_ptr<Expr> cond = nullptr;
    unique_ptr<Block> body = nullptr;
    switch(current_tok_.tipo) {
        case TOK_PADRAO:
            is_caso = false;
            break;
        case TOK_CASO:
            is_caso = true;
            break;
        default:
            report_syntax<unexpected_token>(current_tok_,
                    vector{ TOK_CASO, TOK_PADRAO });
            return nullptr;
    }
    Loc loc = current_tok_.loc;
    advance_token(); // consome 'caso' ou 'padrão'
    // Se a palavra-chave 'caso' foi usada, é necessário processar uma condição
    if(is_caso) {
        // Produção de erro: condição ausente
        if(current_tok_.tipo == TOK_OPEN_CURLY) {
            loc.extend_to(current_tok_.loc);
            report<unique_err>(loc, "condição ausente; quando a "
                    "palavra-chave 'caso' é usada, uma condição deve ser fornecida");
            ok = false;
        } else {
            Tipo_primitivo cond_t;
            loc = current_tok_.loc;
            cond = expression(cond_t);
            if(cond == nullptr) ok = false;
            loc.extend_to(current_tok_.loc);

            // O tipo da condição depende do tipo da variável de controle. NOTA
            // se o tipo for dado como inválido, nenhuma verificação é feita. Isso
            // porque esse parâmetro indica que houve um erro na especificação
            // da variável de controle
            if(ok && control_t != TIPO_INVALIDO && cond_t != control_t) {
                report<unexpected_type>(loc, cond_t, control_t);
                ok = false;
            }
        }
    }
    if(!is_caso || (current_tok_.tipo != TOK_CASO
            && current_tok_.tipo != TOK_PADRAO)) {
        body = block();
        if(body == nullptr)
            ok = false;
    }
    if(!ok) return nullptr;
    return make_unique<Caso>(std::move(cond), std::move(body));
}

// Processa uma estrutura escolha-caso
std::unique_ptr<Stmt> Parser::escolha() {
    Str name;
    bool ok = true;
    bool is_const = false;
    Tipo_primitivo control_t = TIPO_INVALIDO;
    Symbol_id control = NO_SYMBOL;
    Loc open_curly = current_tok_.loc;
    advance_token(); // consome 'escolha'

    // Eu acho hilário o fato de que o escolha-caso é internamente implementado
    // usando um switch-case. Os deuses da programação têm bom humor
    switch(current_tok_.tipo) {
        case TOK_OPEN_CURLY:
            // Quando a variável de controle é omitida, o escolha-caso vira
            // meramente um atalho para a escrita de cadeias se-senão arbitrárias
            control_t = TIPO_LOGICO;
            open_curly = current_tok_.loc;
            advance_token(); // consome '{'
            break;
        case TOK_CONST:
            is_const = true;
            // fallthrough
        case TOK_IDENT:
            name = intern_token();
            control = names_.resolve(name);
            if(control == NO_SYMBOL) {
                // Aqui o tipo é deixado como inválido. Não há necessidade de
                // entrar em pânico aqui; está tudo sob controle!
                report<undefined_ref>(current_tok_.loc,
                        scan_.peek_text(), is_const);
                ok = false;
            } else control_t = table_->get_tipo(control);
            advance_token(); // consome variável de controle
            open_curly = current_tok_.loc;
            if(current_tok_.tipo != TOK_OPEN_CURLY) {
                report_syntax<unique_err>(current_tok_.loc,
                        "após a palavra-chave 'escolha', espera-se apenas uma "
                        "variável ou constante de controle");
                ok = false;
                sync();
            }
            if(current_tok_.tipo == TOK_OPEN_CURLY) {
                open_curly = current_tok_.loc;
                advance_token(); // consome '{'
            } else return nullptr; // sintaxe quebrada demais
            break;
        default:
            report_syntax<unexpected_token>(current_tok_,
                    vector{ TOK_OPEN_CURLY, TOK_IDENT, TOK_CONST });
            ok = false;
            sync();
            // O tipo aqui também é deixado como inválido
            if(current_tok_.tipo == TOK_OPEN_CURLY) {
                open_curly = current_tok_.loc;
                advance_token(); // consome '{'
            }
    }

    // Agora, processam-se os casos
    // TODO verificar que há apenas um caso padrão!
    vector<unique_ptr<Caso>> casos;
    while(current_tok_.tipo != TOK_CLOSE_CURLY
            && current_tok_.tipo != TOK_END) {
        auto caso = Parser::caso(control_t);
        if(caso == nullptr) {
            // Procuramos por 'caso' ou 'padrão' para sincronizar
            while(current_tok_.tipo != TOK_CASO
                    && current_tok_.tipo != TOK_PADRAO
                    && current_tok_.tipo != TOK_CLOSE_CURLY
                    && current_tok_.tipo !=  TOK_END)
                advance_token();
            ok = false;
            continue;
        }
        casos.push_back(std::move(caso));
    }
    if(current_tok_.tipo != TOK_CLOSE_CURLY) {
        report_syntax<unique_err>(open_curly, "chave aberta não foi fechada");
        ok = false;
    } else advance_token(); // consome '}'

    if(!ok) return nullptr;
    return make_unique<Escolha>(control, std::move(casos));
}
