#include <stdio.h>
#include <stdarg.h>

#include "code.h"
#include "def/prog_desc.h"

#include "utils/files.h"
#include "utils/memory.h"
#include "utils/ptr_vec.h"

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

// Emite o bloco global, que diferencia-se dos demais por não ser delimitado
// por chaves. O compilador de C rejeita o código se elas estiverem presentes
static void code_global_block(CodeContext *ctx, Stmt *s) {
    PtrVec * vec = s->as.block;
    for(int i = 0; i < vec->count; ++i)
        code_stmt(ctx, vec->contents[i]);
}

void code_gen(CodeContext *ctx) {
    char *prelude = read_file("prelude.c");
    code_emit(ctx, "%s", prelude);
    free_mem(prelude);
    code_global_block(ctx, program_desc_root(&ctx->prog));
}
