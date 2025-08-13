#include "sym.h"
#include "code.h"

#include "tipos.h"
#include "ast/call.h"
#include "string/view.h"

static void code_args(CodeContext *ctx, Args *args, int pos_var) {
    bool first = true;
    for(int i = 0; i < args->count; ++i) {
        // TODO emitir um typecast quando o parâmetro tem um tipo vetorial
        if(!first) code_emit(ctx, ", ");
        else first = false;
        if(args->contents[i].ref) {
            code_emit(ctx, "&");
            code_lval(ctx, args->contents[i].as.ref);
            continue;
        }
        if(pos_var > 0 && i >= pos_var)
            code_emit(ctx, "__perdiz_qualquer_from_%s",
                    tipo_simples_text[args->contents[i].as.val->dt]);
        code_expr(ctx, args->contents[i].as.val);
    }
}

void code_call(CodeContext *ctx, Call call, int pos_var) {
    StringView name = st_get_name(&ctx->prog.syms, call.sym);
    code_emit(ctx, "%s(", SV_fmt(name));
    code_args(ctx, call.args, pos_var);
    code_emit(ctx, ")");
}
