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

#include "ast.h"
#include "sym.h"
#include "tipos.h"
#include "def/prog_desc.h"

void program_desc_init(ProgramDesc *prog, Ast ast,
        SymTable syms, TipoArena tipos) {
    prog->ast = ast;
    prog->syms = syms;
    prog->tipos = tipos;
}

void program_desc_free(ProgramDesc *prog) {
    ast_free(&prog->ast);
    st_free(&prog->syms);
    tipo_arena_free(&prog->tipos);
}

Stmt *program_desc_root(const ProgramDesc *prog) {
    return prog->ast.root;
}

void program_desc_discard_ast(ProgramDesc *prog) {
    ast_free(&prog->ast);
}
