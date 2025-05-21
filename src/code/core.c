#include <stdio.h>
#include <stdarg.h>

#include "code.h"
#include "def/prog_desc.h"

#include "string/core.h"
#include "string/repo.h"
#include "string/view.h"

void code_ctx_init(CodeContext *ctx, ProgramDesc prog, FILE *out) {
    string_repo_init(&ctx->names);
    string_init(&ctx->pad);
    ctx->prog = prog;
    ctx->out = out;
}

void code_ctx_free(CodeContext *ctx) {
    string_repo_free(&ctx->names);
    string_free(&ctx->pad);
}

void code_emit(CodeContext *ctx, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    vfprintf(ctx->out, fmt, args);
    va_end(args);
}

void code_scratch_emit(CodeContext *ctx) {
    StringView scratch = string_get(ctx->pad);
    code_emit(ctx, SV_FMT, SV_ARG(scratch));
    string_clear(&ctx->pad);
}

void code_scratch_clear(CodeContext *ctx) {
    string_clear(&ctx->pad);
}

StringView code_scratch_get(const CodeContext *ctx) {
    return string_get(ctx->pad);
}

// -----------------------------------------------------------------------------

#define ARR_SIZE(arr) (sizeof(arr) / sizeof(arr[0]))

void code_gen(CodeContext *ctx) {
    // Inclusões de bibliotecas padrão logo no início
    const char *includes[] = {
        "stdio", "stdbool", "stddef", "inttypes", "math",
    };
    for(int i = 0; i < ARR_SIZE(includes); ++i)
        code_emit(ctx, "#include <%s.h>\n", includes[i]);

    // Então, é necessário emitir o ambiente de tipagem do programa
    code_type_env(ctx);
}

#undef ARR_SIZE
