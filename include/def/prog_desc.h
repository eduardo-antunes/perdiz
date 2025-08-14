#pragma once

// Define uma estrutura que representa completamente o programa processado,
// agregando sua representação sua representação direta como AST ao seu
// contexto semântico. É o resultado gerado pelo parser

#include "ast.h"
#include "sym.h"
#include "tipos.h"

typedef struct {
    Ast ast;
    SymTable syms;
    TipoArena tipos;
} ProgramDesc;

void program_desc_init(ProgramDesc *prog, Ast ast,
        SymTable syms, TipoArena tipos);
void program_desc_free(ProgramDesc *prog);

// Fornece a raiz da AST do programa
Stmt *program_desc_root(const ProgramDesc *prog);

// Descarta a AST do programa. Útil quando, após o processamento inicial,
// apenas as informações semânticas do programa são necessárias
void program_desc_discard_ast(ProgramDesc *prog);
