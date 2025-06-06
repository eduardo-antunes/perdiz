#include <stdio.h>
#include <stdarg.h>

#include "code.h"
#include "def/prog_desc.h"

#include "utils/files.h"
#include "utils/memory.h"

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
    char *prelude = read_file("prelude.c");
    code_emit(ctx, "%s", prelude);
    free_mem(prelude);
    code_stmt(ctx, program_desc_root(&ctx->prog));
}
