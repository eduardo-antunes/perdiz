#include "sym/func.h"
#include "sym.h"
#include "code.h"

#include "tipos.h"
#include "ast/call.h"
#include "string/view.h"

static void code_args(CodeContext *ctx, Args *args, const Params *p) {
    bool first = true;
    for(int i = 0; i < args->count; ++i) {
        if(!first) code_emit(ctx, ", ");
        else first = false;

        // Um typecast pode ser necessário
        Tipo t = params_get_tipo(p, i);
        if(params_is_ref(p, i) || tipo_vetor_dinamico(t))
            code_tipo_cast(ctx, t);
        if(args->contents[i].ref) {
            code_emit(ctx, "&");
            code_lval(ctx, args->contents[i].as.ref);
            continue;
        }
        if(tipo_eq(tipo_simples_new(TIPO_qualquer), t))
            code_emit(ctx, "__perdiz_qualquer_from_%s",
                    tipo_simples_text[args->contents[i].as.val->dt]);
        code_expr(ctx, args->contents[i].as.val);
    }
}

void code_call(CodeContext *ctx, Call call, const Params *p) {
    StringView name = st_get_name(&ctx->prog.syms, call.sym);
    code_emit(ctx, "%s(", SV_fmt(name));
    code_args(ctx, call.args, p);
    code_emit(ctx, ")");
}
