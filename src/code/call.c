#include "code.h"
#include "ast/expr.h"
#include "ast/args.h"

static void code_args(CodeContext *ctx, Args *args) {
    for(size_t i = 0; i < args->count; ++i) {
        if(args->contents[i].ref)
            code_lval(ctx, args->contents[i].as.ref);
        else code_expr(ctx, args->contents[i].as.val);
        code_emit(ctx, ",");
    }
}

void code_call(CodeContext *ctx, FunCall call) {
    StringView name = st_get_name(&ctx->prog.syms, call.sym);
    code_emit(ctx, SV_FMT "(", SV_ARG(name));
    code_args(ctx, call.args);
    code_emit(ctx, ")");
}
