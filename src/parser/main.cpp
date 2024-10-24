#include "str.h"
#include "tokens.h"
#include "symbols.h"
#include "scanner.h"

#include <memory>
#include <cassert>
using std::make_unique;

#include "parser.h"
using namespace parse_diag;

Parser::Parser(const char *source_code)
    : table_(make_unique<Sym_table>())
    , strings_(make_unique<String_repo>())
    , scan_(source_code, *strings_)
    , current_tok_(scan_.get_token()) {}

// Avança para o próximo token, retornando o atual
Token Parser::advance_token() {
    // Aqui é um bom lugar para ignorar tokens de erro léxico
    Token tok;
    do {
        tok = current_tok_;
        current_tok_ = scan_.get_token();
    } while(tok.tipo == TOK_ERROR);
    return tok;
}

// Internaliza o token do texto atual; utilizado no processo de resolução
Str Parser::intern_token() {
    assert((current_tok_.tipo == TOK_IDENT || current_tok_.tipo == TOK_CONST)
            && "[?] Tentativa de internalizar algo que não é um identificador");
    Str name = strings_->get(scan_.peek_text());
    return name;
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
        switch(current_tok_.tipo) {
            case TOK_SE:
            case TOK_SEJA:
            case TOK_ENQUANTO:
            case TOK_OPEN_CURLY:
            case TOK_CLOSE_CURLY:
            case TOK_END:
                ok = true;
                break;
            default: advance_token();
        }
    }
    panic_ = false;
}

// Processa um programa completo
std::unique_ptr<AST_node> Parser::parse_program() {
    auto prog = statements();
    if(current_tok_.tipo != TOK_END) {
        report<unexpected_token>(current_tok_, TOK_END);
        return nullptr;
    }
    if(prog->statements.size() == 0) return nullptr;
    return prog;
}

// Realiza a análise sintática/semântica do código-fonte fornecido
Parse_result parse(const char *source_code) {
    Parse_result res;
    Parser p {source_code};
    res.ast = p.parse_program();
    res.table = std::move(p.table_);
    res.strings = std::move(p.strings_);
    return res;
}
