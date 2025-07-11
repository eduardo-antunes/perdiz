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
    code_emit(ctx, "#include \"perdiz_prelude.h\"\n\n");
    code_stmt(ctx, program_desc_root(&ctx->prog));
    code_emit(ctx, "\nint main() {\n"
            CODE_pre "prelude_init();\n"
            "int32_t ret = início();\n"
            CODE_pre "prelude_free();\n"
            "return ret;\n}\n");
}
