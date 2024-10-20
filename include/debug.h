#ifndef RASCUNHO_DEBUG_H
#define RASCUNHO_DEBUG_H

// Utilitários para a depuração do compilador. A maioria se destina à impressão
// das estruturas e representações usadas no programa

#include "ast.h"
#include "str.h"

// Produz e imprime os tokens correspondentes a um código
void tokenize(const char *source_code);

// Adotando o formato da linguagem lisp, imprime uma árvore sintática
void lisp_print_ast(const AST_node &ast, const String_repo &strings);

#endif // RASCUNHO_DEBUG_H
