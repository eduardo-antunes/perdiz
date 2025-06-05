#include "code.h"
#include "ast/expr.h"
#include "ast/lval.h"
#include "ast/args.h"
#include "string/view.h"

#include "sym.h"
#include "tipos.h"
#include "tipos/fields.h"
#include "utils/ptr_vec.h"

static void code_args(CodeContext *ctx, Args *args) {
    bool first = true;
    for(int i = 0; i < args->count; ++i) {
        if(!first) code_emit(ctx, ", ");
        else first = false;

        if(args->contents[i].ref) {
            code_lval(ctx, args->contents[i].as.ref);
            // Vetores podem precisar de argumentos extras auxiliares
            // TODO descobrir como fazer isso exatamente
        } else code_expr(ctx, args->contents[i].as.val);
    }
}

void code_call(CodeContext *ctx, FunCall call) {
    StringView name = st_get_name(&ctx->prog.syms, call.sym);
    code_emit(ctx, "%s(", SV_fmt(name));
    code_args(ctx, call.args);
    code_emit(ctx, ")");
}
