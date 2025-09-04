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

#include "sym.h"
#include "diag.h"
#include "sem_check.h"
#include "def/prog_desc.h"

// Checa se todas as funções declaradas estão implementadas
static void check_func_impl(const SymTable *st, DiagVec *diags) {
    for(int i = 0; i < st->functions.count; ++i) {
        FuncData *f = func_vec_get(&st->functions, i);
        if(!f->impl) diag_message_s(diags, f->loc, SEV_error,
                "função não foi implementada",
                "Adicione um corpo a alguma de suas declarações");
    }
}

void sem_check_all(const ProgramDesc *prog, DiagVec *diags) {
    check_func_impl(&prog->syms, diags);
}
