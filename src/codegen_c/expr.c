#include <inttypes.h>

#include "tipos.h"
#include "codegen_c.h"

static const char *unop_codegen_text[NUM_UNOP] = {
    [ UNOP_mais    ] = "+",
    [ UNOP_menos   ] = "-",
    [ UNOP_negacao ] = "!",
};

static const char *binop_codegen_text[NUM_BINOP] = {
    [ BINOP_sum        ] = "+"  ,
    [ BINOP_sub        ] = "-"  ,
    [ BINOP_mul        ] = "*"  ,
    [ BINOP_div        ] = "/"  ,
    [ BINOP_mod        ] = "%"  ,
    [ BINOP_less       ] = "<"  ,
    [ BINOP_less_eq    ] = "<=" ,
    [ BINOP_greater    ] = ">"  ,
    [ BINOP_greater_eq ] = ">=" ,
    [ BINOP_eq         ] = "==" ,
    [ BINOP_ne         ] = "!=" ,
    [ BINOP_disj       ] = "||" ,
    [ BINOP_conj       ] = "&&" ,
    [ BINOP_exp        ] = NULL ,
    [ BINOP_idiv       ] = NULL ,
};

static void codegen_c_expr_inteiro(CodegenState *c, Expr *expr) {
    codegen_emit(c, "%" PRId32, expr->as.inteiro);
}

static void codegen_c_expr_real(CodegenState *c, Expr *expr) {
    codegen_emit(c, "%g", expr->as.real);
}

static void codegen_c_expr_logico(CodegenState *c, Expr *expr) {
    codegen_emit(c, "%s", expr->as.logico ? "true" : "false");
}

static void codegen_c_expr_carac(CodegenState *c, Expr *expr) {
    codegen_emit(c, "%u", expr->as.carac); // impresso como inteiro mesmo
}

static void codegen_c_expr_texto(CodegenState *c, Expr *expr) {
    codegen_emit(c, SV_FMT, SV_ARG(expr->as.texto));
}

static void codegen_c_expr_ref(CodegenState *c, Expr *expr) {
    codegen_c_lval(c, expr->as.ref);
}

static void codegen_c_expr_call(CodegenState *c, Expr *expr) {
    codegen_c_call(c, expr->as.call);
}

static void codegen_c_expr_vetor(CodegenState *c, Expr *expr) {
    codegen_emit(c, "{");
    for(size_t i = 0; i < expr->as.vetor->count; ++i)
        codegen_c_expr(c, expr->as.vetor->contents[i]);
    codegen_emit(c, "}");
}

static void codegen_c_expr_estrutura(CodegenState *c, Expr *expr) {
    codegen_emit(c, "{");
    for(size_t i = 0; i < expr->as.estrut->count; ++i)
        // Os campos já estão devidamente ordenados
        codegen_c_expr(c, expr->as.estrut->contents[i]);
    codegen_emit(c, "}");
}

static void codegen_c_expr_unaria(CodegenState *c, Expr *expr) {
    codegen_emit(c, "%s", unop_codegen_text[expr->as.unaria.op]);
    codegen_c_expr(c, expr->as.unaria.rhs);
}

static void codegen_c_expr_binaria(CodegenState *c, Expr *expr) {
    const char *op = binop_codegen_text[expr->as.binaria.op];
    if(op != NULL) {
        codegen_c_expr(c, expr->as.binaria.lhs);
        codegen_emit(c, "%s", op);
        codegen_c_expr(c, expr->as.binaria.rhs);
        return;
    }
    switch(expr->as.binaria.op) {
        case BINOP_exp:
            // TODO é necessário que a informação de qual tipo o operador de
            // expoente deve retornar seja de alguma maneira preservada aqui,
            // para que possa ser feito o cast para int quando necessário
            codegen_emit(c, "pow((double)");
            codegen_c_expr(c, expr->as.binaria.lhs);
            codegen_emit(c, ", (double)");
            codegen_c_expr(c, expr->as.binaria.rhs);
            codegen_emit(c, ")");
            break;
        case BINOP_idiv:
            codegen_emit(c, "(int)");
            codegen_c_expr(c, expr->as.binaria.lhs);
            codegen_emit(c, "/(int)");
            codegen_c_expr(c, expr->as.binaria.rhs);
            break;
        default:
            __builtin_unreachable();
    }
}

static void codegen_c_expr_tipo_conv(CodegenState *c, Expr *expr) {
    Tipo tipo = expr->as.tipo_conv.tipo;
    codegen_emit(c, "("); codegen_c_tipo(c, tipo); codegen_emit(c, ")");
    codegen_c_expr(c, expr->as.tipo_conv.expr);
}


// -----------------------------------------------------------------------------

typedef void (*CodegenExprFn)(CodegenState *c, Expr *expr);

static const CodegenExprFn codegen_c_expr_tipo[NUM_EXPR] = {
# define X(name) [ EXPR_##name ] = codegen_c_expr_##name,
    LIST_exprs
# undef X
};


void codegen_c_expr(CodegenState *c, Expr *expr) {
    if(expr == NULL) return; // não deveria acontecer
    codegen_emit(c, "(");
    codegen_c_expr_tipo[expr->tipo](c, expr);
    codegen_emit(c, ")");
}
