#include <stdio.h>
#include <stdarg.h>

#include "code.h"
#include "string/core.h"
#include "def/prog_desc.h"

void code_ctx_init(CodeContext *ctx, ProgramDesc prog, FILE *out) {
    string_init(&ctx->buf);
    ctx->prog = prog;
    ctx->out = out;
}

void code_ctx_free(CodeContext *ctx) {
    string_free(&ctx->buf);
}

void code_emit(CodeContext *ctx, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    vfprintf(ctx->out, fmt, args);
    va_end(args);
}

const char *codebuf_get(CodeContext *ctx) {
    return string_get(&ctx->buf).text;
}

// -----------------------------------------------------------------------------

#define ARR_SIZE(arr) (sizeof(arr) / sizeof(arr[0]))

void code_gen(CodeContext *ctx) {
    // Inclusões de bibliotecas padrão logo no início
    const char *includes[] = {
        "stdio", "stdbool", "stddef", "inttypes",
    };
    for(int i = 0; i < ARR_SIZE(includes); ++i)
        code_emit(ctx, "#include <%s.h>\n", includes[i]);
    code_emit(ctx, "\n");
    code_type_env(ctx); // ambiente de tipagem do programa
}

#undef ARR_SIZE
