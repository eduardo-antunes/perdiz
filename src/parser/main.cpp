#include "str.h"
#include "symbols.h"
#include "parser.h"
#include "tokens.h"

#include <memory>
using std::make_unique;

Parser::Parser(const char *source_code): scan_(source_code) {
    current_tok_ = scan_.get_token();
    table_ = make_unique<Sym_table>();
    names_ = make_unique<String_repo>();
}

// Avança para o próximo token, retornando o atual
Token Parser::advance_token() {
    Token tok = current_tok_;
    current_tok_ = scan_.get_token();
    return tok;
}

// Internaliza o texto do token atual no repositório de strings. Muito útil
// para o tratamento de identificadores
Str Parser::intern_token() {
    return names_->get(scan_.peek_text());
}

// Sincronizar o parser significa garantir que o seu estado estará consistente
// mesmo que um erro tenha ocorrido. Isso é feito descartando tokens até o
// próximo "ponto de sincronização" (um token que indique o começo ou o fim de
// uma nova instrução ou conjunto de instruções) caso o parser esteja em pânico.
// A ideia disso é previnir o problema da cascata de erros
void Parser::sync() {
    if(!panic_) return;
    bool ok = false;
    while(!ok) {
        switch(current_tok_) {
            case TOK_SE:
            case TOK_SEJA:
            case TOK_ENQUANTO:
            case TOK_OPEN_CURLY:
            case TOK_END:
                ok = true;
                break;

            case TOK_SENAO:
            case TOK_CLOSE_CURLY:
                ok = true;
                advance_token();
                // Ajuda a evitar castata de erros em estruturas condicionais
                if(current_tok_ == TOK_SENAO)
                    advance_token();
                break;
            default: advance_token();
        }
    }
    panic_ = false;
}

// Processa um programa completo
std::unique_ptr<AST_node> Parser::program() {
    auto prog = statements();
    if(current_tok_ != TOK_END) {
        report_unexpected(TOK_END);
        return nullptr;
    }
    if(prog->statements.size() == 0) return nullptr;
    return prog;
}

// Realiza a análise sintática/semântica do código-fonte fornecido
Parse_result parse(const char *source_code) {
    Parse_result res;
    Parser p {source_code};
    res.ast = p.program();
    res.table = std::move(p.table_);
    res.names = std::move(p.names_);
    return res;
}
