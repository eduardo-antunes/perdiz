#include "sym.h"
#include "code.h"
#include "tipos.h"

#include "ast/lval.h"
#include "def/prog_desc.h"

static void code_lval_sym(CodeContext *ctx, Lval *lval) {
    Symbol sym = lval->as.sym;
    Tipo t = st_get_tipo(&ctx->prog.syms, sym);
    StringView name = st_get_name(&ctx->prog.syms, sym);
    switch(st_get_categoria(&ctx->prog.syms, sym)) {
        case SYM_ref:
            if(!tipo_vetor(t)) code_emit(ctx, "(*");
            code_emit(ctx, "%s", SV_fmt(name));
            if(!tipo_vetor(t)) code_emit(ctx, ")");
            break;
        case SYM_var:
        case SYM_const:
            code_emit(ctx, "%s", SV_fmt(name));
            break;
        default:
            __builtin_unreachable();
    }
}

static void code_lval_arr(CodeContext *ctx, Lval *lval) {
    code_lval(ctx, lval->as.arr.base);
    code_emit(ctx, "[");
    code_expr(ctx, lval->as.arr.index);
    code_emit(ctx, "]");
}

static void code_lval_estrut(CodeContext *ctx, Lval *lval) {
    code_lval(ctx, lval->as.estrut.base);
    code_emit(ctx, ".f%d", lval->as.estrut.field);
}

// -----------------------------------------------------------------------------

typedef void (*CodegenLvalFn)(CodeContext *ctx, Lval *lval);

static const CodegenLvalFn code_lval_tipo[NUM_LVAL] = {
# define X(name) [ LVAL_##name ] = code_lval_##name,
    LIST_lvals
# undef X
};

void code_lval(CodeContext *ctx, Lval *lval) {
    if(lval == NULL) return; // não deveria acontecer
    code_lval_tipo[lval->tipo](ctx, lval);
}
