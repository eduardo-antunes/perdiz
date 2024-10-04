#include <memory>
#include <string_view>
#include <fmt/core.h>
#include <vector>

#include "op.h"
#include "ast.h"
#include "str.h"
#include "symbols.h"
#include "tipos.h"
#include "tokens.h"
#include "scanner.h"
#include "parser.h"

using std::vector;
using std::unique_ptr;
using std::make_unique;
using std::string_view;
using fmt::format;
using fmt::print;

// Analisador sintático/semântico
class Parser {
public:
    bool panic_ = false;
    bool had_error_ = false;
    unique_ptr<SymbolTable> table_; // tabela de símbolos
    unique_ptr<StringRepo> names_;  // repositório de nomes internalizados

    Parser(const char *source_code): scan_(source_code) {
        current_tok_ = scan_.get_token();
        table_ = make_unique<SymbolTable>();
        names_ = make_unique<StringRepo>();
    }

private:
    Scanner scan_;      // analisador léxico
    Token current_tok_; // token atual (para lookahead)
    NameSpace ns_;      // associação entre nomes e símbolos

    // Avança para o próximo token, retornando o atual
    Token advance_token() {
        Token tok = current_tok_;
        current_tok_ = scan_.get_token();
        return tok;
    }

    // Método principal para a comunicação de erros ao usuário. Reporta um erro
    // em uma posição específica com uma mensagem
    void report_error(string_view message, int line, int col) {
        if (panic_) return; // em modo de pânico, erros são ignorados
        print(stderr, "[!] Erro na linha {}, coluna {}: {}\n", line, col, message);
        // Modo de pânico é ativado quando um erro ocorre. Isso previne o
        // problema da cascata de erros quando o estado do parser é indefinido
        panic_ = true;
        had_error_ = true;
    }

    // Reporta um erro relativo ao token atual
    void report_error(string_view message) {
        report_error(message, scan_.line_, scan_.col_);
    }

    // Reporta um erro de token inesperado relativo ao token atual. Esse é um
    // tipo de erro bastante frequente
    void report_unexpected() {
        if(current_tok_ == TOK_END) {
            report_error("final inesperado do código-fonte");
            return;
        }
        auto msg = format("símbolo inesperado '{}'", scan_.peek_text());
        report_error(msg);
    }

    // Reporta um erro de token inesperado relativo ao token atual em situações
    // onde esperava-se uma certa categoria de token, descrita na mensagem
    void report_unexpected(string_view message) {
        if (panic_) return;
        report_unexpected();
        print(stderr, "[?] Esperava {} nessa posição\n", message);
    }

    // Reporta um erro de token inesperado relativo ao token atual em situações
    // onde esperava-se um token específico
    inline void report_unexpected(Token expected) {
        report_unexpected(token_user_text[expected]);
    }

    // Reporta um erro relativo a um símbolo (variável/constante)
    void report_sym(string_view why) {
        const char *h;
        switch(current_tok_) {
            case TOK_IDENT: h = "variável"; break;
            case TOK_CONST: h = "constante"; break;
            default: h = "???";
        }
        auto message = format("{} '{}' {}", h, scan_.peek_text(), why);
        report_error(message);
    }

    // Internaliza o texto do token atual
    inline StringId intern_tok() { return names_->get(scan_.peek_text()); }

    // Descarta tokens até encontrar um ponto de sincronização, caso esteja
    // em modo de pânico
    void sync() {
        if(!panic_) return;
        bool at_sync = false;
        while(!at_sync) {
            switch(current_tok_) {
                case TOK_SEJA:
                case TOK_OPEN_CURLY:
                case TOK_CLOSE_CURLY:
                case TOK_END:
                    at_sync = true;
                    break;
                default: advance_token();
            }
        }
        panic_ = false;
    }

    // Processa uma instrução qualquer
    unique_ptr<Stmt> statement() {
        unique_ptr<Stmt> ret = nullptr;
        switch(current_tok_) {
            case TOK_ENQUANTO:
                ret = enquanto();
                break;
            case TOK_OPEN_CURLY:
                // Blocos de instruções se iniciam com '}'
                ret = block();
                break;
            case TOK_SEJA:
                ret = seja_declaration();
                break;
            case TOK_IDENT:
            case TOK_CONST:
                ret = atrib();
                break;
            default:
                report_unexpected();
        }
        // Ponto-e-vírgula é opcional e ignorado ao final de toda instrução
        while(current_tok_ == TOK_SEMI)
            advance_token();
        return ret;
    }

    // Processa uma sequência de instruções. Para caso encontre uma chave
    // fechada (para blocos delimitadas por {}) ou o final do arquivo
    unique_ptr<Block> statements() {
        vector<unique_ptr<Stmt>> statements;
        while(current_tok_ != TOK_CLOSE_CURLY
                && current_tok_ != TOK_END) {
            auto node = statement();
            if(node != nullptr)
                statements.push_back(std::move(node));
            sync();
        }
        return make_unique<Block>(std::move(statements));
    }

    // Processa uma estrutura de repetição 'enquanto'
    unique_ptr<Enquanto> enquanto() {
        Tipo cond_t;
        advance_token(); // consome palavra-chave 'enquanto'
        int line = scan_.line_, col = scan_.col_;
        auto cond = expression(cond_t);
        if(cond == nullptr) return nullptr;
        // O tipo da condição deve sempre ser lógico
        if(cond_t != TIPO_LOGICO) {
            auto msg = format("condição da estrutura enquanto deve ser do tipo lógico;"
                    " obtive {}", tipo_text[cond_t]);
            report_error(msg, line, col);
            return nullptr;
        }
        auto body = block();
        if(body == nullptr) return nullptr;
        return make_unique<Enquanto>(std::move(cond), std::move(body));
    }

    // Processa um bloco de instruções, delimitado por {}
    unique_ptr<Block> block() {
        // Salva localização da chave aberta, para mensagens de erro
        int line = scan_.line_, col = scan_.col_;
        advance_token(); // consome '{'
        // Um bloco de instruções define um escopo local
        ns_.init_scope();
        auto contents = statements();
        ns_.del_scope();

        if(current_tok_ != TOK_CLOSE_CURLY) {
            report_error("chave aberta não foi fechada", line, col);
            return nullptr;
        }
        advance_token(); // consome '}'
        return contents;
    }

    // Processa uma declaração de variável ou constante. Introduz um novo
    // símbolo no escopo atual, o que se reflete na tabela
    unique_ptr<SejaDecl> seja_declaration() {
        advance_token(); // consome 'seja'
        switch(current_tok_) {
            case TOK_IDENT:
            case TOK_CONST:
                break;
            default:
                report_unexpected("um identificador");
                return nullptr;
        }
        StringId name = intern_tok();
        SymbolId sym = ns_.resolve_local(name);
        if(sym != BAD_SYMBOL) {
            report_sym("já havia sido declarada nesse escopo");
            return nullptr;
        }
        advance_token(); // consome identificador

        int line = scan_.line_, col = scan_.col_;
        Tipo tipo_anotado = TIPO_AUSENTE;
        if(current_tok_ == TOK_TIPO) {
            tipo_anotado = static_cast<Tipo>(scan_.last_int());
            advance_token(); // consome a anotação de tipo
        }
        if(current_tok_ != TOK_EQUAL) {
            report_unexpected(TOK_EQUAL);
            return nullptr;
        }
        advance_token(); // consome '='

        Tipo t;
        auto expr = expression(t);
        if(expr == nullptr) return nullptr;
        if(tipo_anotado != TIPO_AUSENTE && t != tipo_anotado) {
            // Erro de tipo: anotação não bate com o tipo real
            auto msg = format("esperava tipo {}, obtive {}",
                    tipo_text[tipo_anotado], tipo_text[t]);
            report_error(msg, line, col);
            return nullptr;
        }

        // O símbolo declarado deve ser inserido no namespace e na tabela. NOTA:
        // há aqui a suposição de que o símbolo dessa declaração é o sucessor do
        // da última declaração. Cabe à implementação do namespace manter esse
        // padrão sempre
        sym = ns_.declare_name(name);
        table_->push_back({ name, t });
        return make_unique<SejaDecl>(sym, std::move(expr));
    }

    // Processa uma atribuição simples
    unique_ptr<Atrib> atrib() {
        StringId name = intern_tok();
        if(current_tok_ == TOK_CONST) {
            report_sym("não pode ter seu valor alterado");
            return nullptr;
        }
        SymbolId sym = ns_.resolve(name);
        if(sym == BAD_SYMBOL) {
            report_sym("desconhecida");
            return nullptr;
        }
        Tipo tipo = (*table_)[sym].tipo;

        advance_token(); // consome identificador
        if(current_tok_ != TOK_EQUAL) {
            report_unexpected(TOK_EQUAL);
            return nullptr;
        }
        advance_token(); // consome '='

        Tipo t;
        auto expr = expression(t);
        if(expr == nullptr) return nullptr;
        if(t != tipo) {
            auto msg = format("esperava tipo {} na atribuição, obtive {}",
                    tipo_text[tipo], tipo_text[t]);
            report_error(msg);
            return nullptr;
        }

        return make_unique<Atrib>(sym, std::move(expr));
    }

    // É no processamento de expressões que precisamos lidar mais intensamente
    // com a questão dos tipos. Cada função relacionada a essa lógica tem um
    // parâmetro de saída, res, que fornece o tipo da expressão processada.

    // Processa uma expressão completa
    unique_ptr<Expr> expression(Tipo &res);

    // Expressões primárias: literais, identificadores e parênteses
    unique_ptr<Expr> primary_expr(Tipo &res) {
        res = TIPO_AUSENTE;
        unique_ptr<Expr> node = nullptr;

        switch(current_tok_) {
            case TOK_IDENT:
            case TOK_CONST: {
                // Checa se essa não é uma referência inválida
                StringId name = intern_tok();
                SymbolId sym = ns_.resolve(name);
                if(sym == BAD_SYMBOL) {
                    report_sym("desconhecida");
                } else {
                    node = make_unique<SymExpr>(sym);
                    res = (*table_)[sym].tipo;
                }
                break;
            }
            case TOK_INTEIRO:
                node = make_unique<IntExpr>(scan_.last_int());
                res = TIPO_INTEIRO;
                break;
            case TOK_REAL:
                node = make_unique<RealExpr>(scan_.last_real());
                res = TIPO_REAL;
                break;
            case TOK_LOGICO:
                node = make_unique<LogExpr>(scan_.last_bool());
                res = TIPO_LOGICO;
                break;
            case TOK_OPEN_PAREN: {
                int line = scan_.line_, col = scan_.col_;
                advance_token();
                // A expressão entre parênteses pode ser vazia
                if(current_tok_ == TOK_CLOSE_PAREN) break;
                node = expression(res);
                if(current_tok_ != TOK_CLOSE_PAREN)
                    report_error("parêntese aberto não foi fechado", line, col);
                break;
            }
            default:
                report_unexpected("um valor qualquer ou expressão entre parênteses");
        }
        // Sempre avançamos pelo menos um token nesse método, a fim de evitar
        // que o parser trave em casos de erro
        advance_token();
        return node;
    }

    // Expressões unárias: negação lógica e aritmética
    unique_ptr<Expr> unary_expr(Tipo &res) {
        UnaryOp op;
        Tipo esperado;
        switch(current_tok_) {
            case TOK_MINUS:
                op = UNOP_MINUS;
                esperado = TIPO_NUMERICO;
                break;
            case TOK_NEG:
                op = UNOP_NEG;
                esperado = TIPO_LOGICO;
                break;
            default:
                return primary_expr(res);
        }
        advance_token();
        int line = scan_.line_, col = scan_.col_;
        // Os operadores unários são associativos pela direita. A implicação
        // disso no código é que esse método deve chamar a si mesmo
        auto rhs = unary_expr(res);
        if(rhs == nullptr) return nullptr;

        // Verificação de tipo
        if(!TIPO_ACEITO(esperado, res)) {
            auto msg = format("esperava operando do tipo {}, obtive {}",
                    tipo_text[esperado], tipo_text[res]);
            report_error(msg, line, col);
            return nullptr;
        }
        return make_unique<UnaryExpr>(op, std::move(rhs));
    }

    // Lado direito de expressões binárias com uma certa precedência
    unique_ptr<Expr> binary_rhs(int min_precedence, unique_ptr<Expr> lhs,
            int lhs_line, int lhs_col, Tipo &res) {
        // Série de pares (op, expr), onde op é um operador binário e expr é uma
        // expressão unária; consome apenas operadores com precedência acima
        // do mínimo fornecido
        Tipo lhs_t = res, rhs_t;
        while(true) {
            auto [op, prec] = binop(current_tok_);
            if(prec < min_precedence) return lhs; // acabamos
            advance_token();

            int rhs_line = scan_.line_, rhs_col = scan_.col_;
            auto rhs = unary_expr(rhs_t);
            if(rhs == nullptr) return nullptr;

            // Devemos agora observar a precedência do próximo operador para
            // saber onde a expressão unária que acabamos de processar se
            // encaixa. Esse é o coração do algoritmo
            auto [_, next_prec] = binop(current_tok_);
            if(prec < next_prec) {
                rhs = binary_rhs(prec + 1, std::move(rhs),
                        rhs_line, rhs_col, rhs_t);
                if(rhs == nullptr) return nullptr;
            }

            // Verificação de tipos
            bool erro = false;
            auto [esperado, resultado] = binop_tipos(op);
            if(!TIPO_ACEITO(esperado, lhs_t)) {
                auto msg = format("esperava operando esquerdo do tipo {}, obtive {}",
                        tipo_text[esperado], tipo_text[lhs_t]);
                report_error(msg, lhs_line, lhs_col);
                erro = true;
            }
            if(!TIPO_ACEITO(esperado, rhs_t)) {
                if(erro) panic_ = false; // reporta ambos os erros
                auto msg = format("esperava operando direito do tipo {}, obtive {}",
                        tipo_text[esperado], tipo_text[rhs_t]);
                report_error(msg, rhs_line, rhs_col);
                erro = true;
            }
            if(erro) return nullptr;
            res = resultado;
            if(res == TIPO_NUMERICO) {
                // O tipo numérico é uma ficção. Ele indica que o resultado será
                // real se ao menos um dos operandos for real; do contrário, o
                // resultado deverá ser inteiro
                res = (lhs_t == TIPO_REAL || rhs_t == TIPO_REAL) ?
                    TIPO_REAL : TIPO_INTEIRO;
            }
            lhs = make_unique<BinExpr>(op, std::move(lhs), std::move(rhs));
            lhs_t = res;
        }
    }

    // Expressões binárias
    unique_ptr<Expr> binary_expr(Tipo &res) {
        int line = scan_.line_, col = scan_.col_;
        auto lhs = unary_expr(res);
        if(lhs == nullptr) return nullptr;
        // Precedência mínima nesse ponto é a mais baixa possível
        return binary_rhs(0, std::move(lhs), line, col, res);
    }

public:
    // Processa programa completo
    unique_ptr<AST_node> program() {
        auto prog = statements();
        if(current_tok_ != TOK_END) {
            report_unexpected(TOK_END);
            return nullptr;
        }
        if(prog->statements.size() == 0) return nullptr;
        return prog;
    }
};

unique_ptr<Expr> Parser::expression(Tipo &res) {
    return binary_expr(res);
}

// Realiza a análise sintática/semântica do código-fonte fornecido
ParseResult parse(const char *source_code) {
    ParseResult res;
    Parser parse(source_code);
    res.ast = parse.program();
    res.table = std::move(parse.table_);
    res.names = std::move(parse.names_);
    return res;
}
