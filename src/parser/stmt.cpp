#include "ast.h"
#include "symbols.h"
#include "tipos.h"
#include "tokens.h"

#include <vector>
#include <memory>
using std::vector;
using std::unique_ptr;
using std::make_unique;

#include "parser.h"
#include "diagnostics/parser.h"
using namespace parse_diag;

// Processa uma estrutura de repetição 'enquanto'
unique_ptr<Stmt> Parser::enquanto() {
    Tipo cond_t;
    bool ok = true;
    unique_ptr<Expr> cond = nullptr;

    Loc loc = current_tok_.loc;
    advance_token(); // consome 'enquanto'
    // Produção de erro: condição ausente
    if(current_tok_.tipo == TOK_OPEN_CURLY) {
        loc.extend_to(current_tok_.loc);
        report<unique_err>(loc, "condição ausente no 'enquanto'");
        ok = false;
    } else {
        // Processa a condição
        loc = current_tok_.loc;
        cond = expression(cond_t);
        if(cond == nullptr) ok = false;
        loc.extend_to(current_tok_.loc);

        // O tipo da condição deve sempre ser lógico
        if(ok && cond_t != TIPO_LOGICO) {
            report<unexpected_type>(loc, cond_t, TIPO_LOGICO);
            ok = false;
        }
    }
    auto body = block();
    if(body == nullptr || !ok) return nullptr;
    return make_unique<Enquanto>(std::move(cond), std::move(body));
}

// Processa uma estrutura condicional 'se-senão'
std::unique_ptr<Stmt> Parser::se() {
    Tipo cond_t;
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
std::unique_ptr<Caso> Parser::caso(Tipo control_t) {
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
            Tipo cond_t;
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
    Tipo control_t = TIPO_INVALIDO;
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

// Processa uma declaração de variável ou constante. Introduz um novo
// símbolo no escopo atual, o que se reflete na tabela
unique_ptr<Stmt> Parser::seja() {
    bool ok = true;
    bool is_const = false;
    advance_token(); // consome 'seja'
    switch(current_tok_.tipo) {
        case TOK_CONST:
            is_const = true;
            break;
        case TOK_IDENT:
            break;
        default:
            report_syntax<unexpected_token>(current_tok_,
                    vector{ TOK_IDENT, TOK_CONST });
            return nullptr;
    }
    Str name = intern_token();
    Symbol_id sym = names_.resolve_local(name);
    if(sym != NO_SYMBOL) {
        report<redeclaration>(current_tok_.loc, scan_.peek_text(), is_const);
        ok = false;
    }
    advance_token(); // consome identificador

    Tipo tipo_anotado = TIPO_INVALIDO;
    if(current_tok_.tipo == TOK_TIPO) {
        tipo_anotado = static_cast<Tipo>(scan_.last_int());
        advance_token(); // consome a anotação de tipo
    }
    if(current_tok_.tipo != TOK_EQUAL) {
        report_syntax<unexpected_token>(current_tok_, TOK_EQUAL);
        return nullptr;
    }
    advance_token(); // consome '='

    Tipo t;
    Loc loc = current_tok_.loc;
    auto expr = expression(t);
    loc.extend_to(current_tok_.loc);
    if(expr == nullptr) return nullptr;
    if(tipo_anotado != TIPO_INVALIDO && t != tipo_anotado) {
        // Erro de tipo: anotação não bate com o tipo real. Para evitar cascatas
        // de erros sem sentido, se a execução tomar esse caminho, uma definição
        // de tipo inválid é criada
        report<unexpected_type>(loc, t, tipo_anotado);
        t = TIPO_INVALIDO;
    }
    if(!ok) return nullptr;

    // O símbolo declarado deve ser inserido no namespace e na tabela. NOTA:
    // há aqui a suposição de que o símbolo dessa declaração é o sucessor do
    // da última declaração. Cabe à implementação do namespace manter esse
    // padrão sempre
    sym = names_.declare_name(name);
    table_->add(name, t);
    return make_unique<Seja_decl>(sym, std::move(expr));
}

// Processa uma atribuição simples
unique_ptr<Stmt> Parser::atrib() {
    bool ok = true;
    Tipo tipo = TIPO_INVALIDO;

    Loc id_loc = current_tok_.loc;
    bool is_const = (current_tok_.tipo == TOK_CONST);
    std::string_view id = scan_.peek_text();

    Str name = intern_token();
    Symbol_id sym = names_.resolve(name);
    if(sym == NO_SYMBOL) {
        if(ok) report<undefined_ref>(id_loc, id, is_const);
        ok = false;
    } else tipo = table_->get_tipo(sym);

    advance_token(); // consome identificador
    if(current_tok_.tipo != TOK_EQUAL) {
        report_syntax<unexpected_token>(current_tok_, TOK_EQUAL);
        return nullptr;
    }
    advance_token(); // consome '='

    Tipo t;
    Loc loc = current_tok_.loc;
    auto expr = expression(t);
    if(expr == nullptr) return nullptr;
    loc.extend_to(current_tok_.loc);

    if(tipo != TIPO_INVALIDO && t != tipo) {
        report<unexpected_type>(loc, t, tipo);
        ok = false;
    }
    if(is_const) {
        // Esse erro é deixado por último para que sua ocorrência não previna a
        // reportagem dos outros tipos de erros semânticos que podem rolar
        report<change_const>(id_loc, id);
        ok = false;
    }
    if(!ok) return nullptr;
    return make_unique<Atrib>(sym, std::move(expr));
}
// Processa uma instrução qualquer
unique_ptr<Stmt> Parser::stmt() {
    unique_ptr<Stmt> ret = nullptr;
    switch(current_tok_.tipo) {
        case TOK_ENQUANTO:
            ret = enquanto();
            break;
        case TOK_ESCOLHA:
            ret = escolha();
            break;
        case TOK_SE:
            ret = se();
            break;
        case TOK_OPEN_CURLY:
            // Blocos de instruções se iniciam com '}'
            ret = block();
            break;
        case TOK_SEJA:
            ret = seja();
            break;
        case TOK_IDENT:
        case TOK_CONST:
            ret = atrib();
            break;
        default:
            report_syntax<unexpected_element>(current_tok_,
                    "uma instrução qualquer");
    }
    // Ponto-e-vírgula é opcional e ignorado ao final de toda instrução
    while(current_tok_.tipo == TOK_SEMI)
        advance_token(); // consome ';'
    return ret;
}

// Processa uma sequência de instruções. Para caso encontre uma chave
// fechada (para blocos delimitadas por {}) ou o final do arquivo
unique_ptr<Block> Parser::statements(bool end_curly) {
    vector<unique_ptr<Stmt>> statements;
    while(current_tok_.tipo != TOK_END) {
        if(end_curly && current_tok_.tipo == TOK_CLOSE_CURLY) break;
        auto node = stmt();
        if(node != nullptr)
            statements.push_back(std::move(node));
        sync();
    }
    return make_unique<Block>(std::move(statements));
}

// Processa um bloco de instruções, delimitado por {}
unique_ptr<Block> Parser::block() {
    Loc open_curly;
    if(current_tok_.tipo != TOK_OPEN_CURLY) {
        report_syntax<unexpected_token>(current_tok_, TOK_OPEN_CURLY);
        return nullptr;
    }
    if(current_tok_.tipo == TOK_OPEN_CURLY) {
        open_curly = current_tok_.loc;
        advance_token(); // consome '{'
    } else return nullptr;

    // Um bloco de instruções define um escopo local
    names_.init_scope();
    auto contents = statements(true); // termina com '}'
    names_.del_scope();

    if(current_tok_.tipo != TOK_CLOSE_CURLY) {
        report_syntax<unique_err>(open_curly, "chave aberta não foi fechada");
        return nullptr;
    }
    advance_token(); // consome '}'
    return contents;
}
