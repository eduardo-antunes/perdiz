/*
Esse arquivo é parte do compilador da linguagem perdiz.
Copyright (C) 2025  Eduardo Antunes S. Vieira <eduardoantunes986@gmail.com>

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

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
