#ifndef RASCUNHO_PARSER_H
#define RASCUNHO_PARSER_H

#include <memory>
#include <vector>

#include "ast.h"
#include "str.h"
#include "symbols.h"

// Representação de um programa após análise
struct ParseResult {
    std::unique_ptr<AST_node> ast;
    std::unique_ptr<SymbolTable> table;
    std::unique_ptr<StringRepo> names;
};

// Realiza a análise sintática/semântica do código-fonte fornecido
ParseResult parse(const char *source_code);

#endif // RASCUNHO_PARSER_H
