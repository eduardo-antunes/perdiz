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

// Desaloca apenas a AST. Bom para casos onde, após um processamento inicial,
// apenas a informação semântica é necessária (e.g. prelúdio)
void program_desc_free_ast(ProgramDesc *prog);
