#include "sym.h"
#include "code.h"

#include "ast/call.h"
#include "string/view.h"

static void code_args(CodeContext *ctx, Args *args, int pos_var) {
    bool first = true;
    for(int i = 0; i < args->count; ++i) {
        if(!first) code_emit(ctx, ", ");
        else first = false;
        if(args->contents[i].ref) {
            code_emit(ctx, "&");
            code_lval(ctx, args->contents[i].as.ref);
            continue;
        }
        // TODO converter para qualquer em caso de variádico
        code_expr(ctx, args->contents[i].as.val);
    }
}

void code_call(CodeContext *ctx, Call call, int pos_var) {
    StringView name = st_get_name(&ctx->prog.syms, call.sym);
    code_emit(ctx, "%s(", SV_fmt(name));
    code_args(ctx, call.args, pos_var);
    code_emit(ctx, ")");
}
