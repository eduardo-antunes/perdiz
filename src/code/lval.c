#include "code.h"
#include "ast/lval.h"
#include "def/prog_desc.h"

static void code_lval_symbol(CodeContext *ctx, Lval *lval) {
    Symbol sym = lval->as.sym;
    StringView name = st_get_name(&ctx->prog.syms, sym);
    switch(st_get_categoria(&ctx->prog.syms, sym)) {
        case SYM_ref:
            code_emit(ctx, "*");
            // fallthrough
        case SYM_var:
        case SYM_const:
            code_emit(ctx, SV_FMT, SV_ARG(name));
            break;
        default:
            __builtin_unreachable();
    }
}

static void code_lval_arr_position(CodeContext *ctx, Lval *lval) {
    code_lval(ctx, lval->as.arr_position.arr);
    code_emit(ctx, "[");
    code_expr(ctx, lval->as.arr_position.index);
    code_emit(ctx, "]");
}

static void code_lval_field_access(CodeContext *ctx, Lval *lval) {
    code_lval(ctx, lval->as.field_access.estrutura);

    // Várias voltas para encontrar o nome do campo...
    Tipo tipo = lval->as.field_access.estrut_tipo;
    Field f = lval->as.field_access.field;
    Fields *fs = tipo_estrutura_fields(tipo);
    StringView name = fields_get_name(fs, f);
    code_emit(ctx, "." SV_FMT, SV_ARG(name));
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
