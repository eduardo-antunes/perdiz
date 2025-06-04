#include "code.h"
#include "ast/expr.h"
#include "ast/args.h"

// Emite a passagem de argumentos auxiliares para vetores
static void emit_size_aux_args(CodeContext *ctx, Tipo t, StringView name) {
    int depth = 0;
    bool done = false;
    while(!done) {
        switch(t.cat) {
            case CAT_vetor:
                code_emit(ctx, ", " CODE_prefix "%s_n%d",
                        SV_fmt(name), depth);
                t = t.as.vetor->interno;
                break;
            case CAT_vs:
                code_emit(ctx, ", " CODE_prefix "%s_n%d",
                        SV_fmt(name), depth);
                // fallthrough
            default:
                done = true;
        }
        depth += 1;
    }
}

static void code_args(CodeContext *ctx, Args *args) {
    bool first = true;
    for(int i = 0; i < args->count; ++i) {
        if(!first) code_emit(ctx, ", ");
        else first = false;

        if(args->contents[i].ref)
            code_lval(ctx, args->contents[i].as.ref);
        else code_expr(ctx, args->contents[i].as.val);
        // TODO descobrir como exatamente isso vai funcionar
        // emit_size_aux_args(ctx, Tipo t, StringView name)
    }
}

void code_call(CodeContext *ctx, FunCall call) {
    StringView name = st_get_name(&ctx->prog.syms, call.sym);
    code_emit(ctx, "%s(", SV_fmt(name));
    code_args(ctx, call.args);
    code_emit(ctx, ")");
}
