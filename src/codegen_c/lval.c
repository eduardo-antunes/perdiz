#include "mod.h"
#include "ast/lval.h"
#include "codegen_c.h"

static void codegen_c_lval_symbol(CodegenState *c, Lval *lval) {
    SymbolId sym = lval->as.sym;
    StringView name = st_get_name(&c->in.symbols, sym);
    switch(st_get_categoria(&c->in.symbols, sym)) {
        case SYM_ref:
            codegen_emit(c, "*");
            // fallthrough
        case SYM_var:
        case SYM_const:
            codegen_emit(c, SV_FMT, SV_ARG(name));
            break;
        default:
            __builtin_unreachable();
    }
}

static void codegen_c_lval_arr_position(CodegenState *c, Lval *lval) {
    codegen_c_lval(c, lval->as.arr_position.arr);
    codegen_emit(c, "[");
    codegen_c_expr(c, lval->as.arr_position.index);
    codegen_emit(c, "]");
}

static void codegen_c_lval_field_access(CodegenState *c, Lval *lval) {
    codegen_c_lval(c, lval->as.field_access.estrutura);

    // Várias voltas para encontrar o nome do campo...
    Tipo tipo = lval->as.field_access.estrut_tipo;
    FieldId f = lval->as.field_access.field;
    Fields *fs = tipo_estrutura_fields(tipo);
    StringView name = fields_get_name(fs, f);
    codegen_emit(c, "." SV_FMT, SV_ARG(name));
}

// -----------------------------------------------------------------------------

typedef void (*CodegenLvalFn)(CodegenState *c, Lval *lval);

static const CodegenLvalFn codegen_c_lval_tipo[NUM_LVAL] = {
# define X(name) [ LVAL_##name ] = codegen_c_lval_##name,
    LIST_OF_LVALS
# undef X
};

void codegen_c_lval(CodegenState *c, Lval *lval) {
    if(lval == NULL) return; // não deveria acontecer
    codegen_c_lval_tipo[lval->tipo](c, lval);
}
