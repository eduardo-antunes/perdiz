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
#include "code.h"
#include "sym/func.h"

#include "tipos.h"
#include "ast/call.h"
#include "string/view.h"

static void code_args(CodeContext *ctx, Args *args, const Params *p) {
    bool first = true, first_var = true;
    for(int i = 0; i < args->count; ++i) {
        if(!first) code_emit(ctx, ", ");
        else first = false;

        if(args->contents[i].ref) {
            code_emit(ctx, "&");
            code_lval(ctx, args->contents[i].as.ref);
            continue;
        }

        Tipo t = params_get_tipo(p, i);
        if(tipo_eq(tipo_simples_new(TIPO_qualquer), t)) {
            if(first_var) {
                // Antes de passar qualquer argumento variádico, passamos o
                // número total de argumentos variádicos, a fim de poder
                // verificar melhor que a chamada foi feita corretamente
                int num_var = args->count - i;
                code_emit(ctx, "%d", num_var);
                if(num_var != 0) code_emit(ctx, ", ");
                first_var = false;
            }
            code_emit(ctx, "__perdiz_qualquer_from_%s",
                    tipo_simples_text[args->contents[i].as.val->dt]);
        }
        code_expr(ctx, args->contents[i].as.val);
    }
    if(p->variadic && first_var) {
        if(!first) code_emit(ctx, ", ");
        code_emit(ctx, "0");
    }
}

void code_call(CodeContext *ctx, Call call, const Params *p) {
    StringView name = st_get_name(&ctx->prog.syms, call.sym);
    code_emit(ctx, "%s(", SV_fmt(name));
    code_args(ctx, call.args, p);
    code_emit(ctx, ")");
}
