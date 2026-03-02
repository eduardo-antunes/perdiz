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

#include <stdio.h>
#include <stdarg.h>

#include "code.h"
#include "def/prog_desc.h"

void code_ctx_init(CodeContext *ctx, ProgramDesc prog, FILE *out) {
    ctx->prog = prog;
    ctx->out = out;
    ctx->loop_depth = -1;
}

void code_emit(CodeContext *ctx, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    vfprintf(ctx->out, fmt, args);
    va_end(args);
}

void code_gen(CodeContext *ctx) {
    code_emit(ctx, "#include <perdiz_prelude.h>\n\n");
    code_emit(ctx, "#include <perdiz_files.h>\n\n");
    code_stmt(ctx, program_desc_root(&ctx->prog));
    code_emit(ctx, "\nint main() {\n"
            CODE_pre "prelude_init();\n"
            "int32_t ret = início();\n"
            CODE_pre "prelude_free();\n"
            "return ret;\n}\n");
}
