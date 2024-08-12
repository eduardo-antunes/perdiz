#ifndef RASCUNHO_PARSER_H
#define RASCUNHO_PARSER_H

#include "ast.h"
#include <memory>

// Realiza a análise sintática do código-fonte fornecido, produzindo uma AST
// (árvore sintática abstrata) como resultado de sua operação
std::unique_ptr<AST_node> parse(const char *source_code);

#endif // RASCUNHO_PARSER_H
