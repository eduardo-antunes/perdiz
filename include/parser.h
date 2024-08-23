#ifndef RASCUNHO_PARSER_H
#define RASCUNHO_PARSER_H

#include "ast.h"
#include "table.h"
#include <memory>

struct ParseResult {
    std::unique_ptr<AST_node> ast;
    std::unique_ptr<SymbolTable> symbols;
};

// Realiza a análise sintática do código-fonte fornecido
ParseResult parse(const char *source_code);

#endif // RASCUNHO_PARSER_H
