#include <inttypes.h>

#include "code.h"
#include "tipos.h"
#include "def/operators.h"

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

static void code_expr_inteiro(CodeContext *ctx, Expr *expr) {
    code_emit(ctx, "%" PRId32, expr->as.inteiro);
}

static void code_expr_real(CodeContext *ctx, Expr *expr) {
    code_emit(ctx, "%g", expr->as.real);
}

static void code_expr_logico(CodeContext *ctx, Expr *expr) {
    code_emit(ctx, "%s", expr->as.logico ? "true" : "false");
}

static void code_expr_carac(CodeContext *ctx, Expr *expr) {
    code_emit(ctx, "%u", expr->as.carac); // impresso como inteiro mesmo
}

static void code_expr_texto(CodeContext *ctx, Expr *expr) {
    code_emit(ctx, SV_FMT, SV_ARG(expr->as.texto));
}

static void code_expr_ref(CodeContext *ctx, Expr *expr) {
    code_lval(ctx, expr->as.ref);
}

static void code_expr_call(CodeContext *ctx, Expr *expr) {
    code_call(ctx, expr->as.call);
}

static void code_expr_vetor(CodeContext *ctx, Expr *expr) {
    code_emit(ctx, "{");
    for(size_t i = 0; i < expr->as.vetor->count; ++i)
        code_expr(ctx, expr->as.vetor->contents[i]);
    code_emit(ctx, "}");
}

static void code_expr_estrutura(CodeContext *ctx, Expr *expr) {
    code_emit(ctx, "{");
    for(size_t i = 0; i < expr->as.estrut->count; ++i)
        // Os campos já estão devidamente ordenados
        code_expr(ctx, expr->as.estrut->contents[i]);
    code_emit(ctx, "}");
}

static void code_expr_unaria(CodeContext *ctx, Expr *expr) {
    code_emit(ctx, "%s", unop_codegen_text[expr->as.unaria.op]);
    code_expr(ctx, expr->as.unaria.rhs);
}

static void code_expr_binaria(CodeContext *ctx, Expr *expr) {
    const char *op = binop_codegen_text[expr->as.binaria.op];
    if(op != NULL) {
        code_expr(ctx, expr->as.binaria.lhs);
        code_emit(ctx, "%s", op);
        code_expr(ctx, expr->as.binaria.rhs);
        return;
    }
    switch(expr->as.binaria.op) {
        case BINOP_exp:
            // TODO é necessário que a informação de qual tipo o operador de
            // expoente deve retornar seja de alguma maneira preservada aqui,
            // para que possa ser feito o cast para int quando necessário
            code_emit(ctx, "pow((double)");
            code_expr(ctx, expr->as.binaria.lhs);
            code_emit(ctx, ", (double)");
            code_expr(ctx, expr->as.binaria.rhs);
            code_emit(ctx, ")");
            break;
        case BINOP_idiv:
            code_emit(ctx, "(int)");
            code_expr(ctx, expr->as.binaria.lhs);
            code_emit(ctx, "/(int)");
            code_expr(ctx, expr->as.binaria.rhs);
            break;
        default:
            __builtin_unreachable();
    }
}

static void code_expr_tipo_conv(CodeContext *ctx, Expr *expr) {
    Tipo tipo = expr->as.tipo_conv.tipo;
    code_emit(ctx, "("); code_tipo(ctx, tipo); code_emit(ctx, ")");
    code_expr(ctx, expr->as.tipo_conv.expr);
}


// -----------------------------------------------------------------------------

typedef void (*CodegenExprFn)(CodeContext *ctx, Expr *expr);

static const CodegenExprFn code_expr_tipo[NUM_EXPR] = {
# define X(name) [ EXPR_##name ] = code_expr_##name,
    LIST_exprs
# undef X
};


void code_expr(CodeContext *ctx, Expr *expr) {
    if(expr == NULL) return; // não deveria acontecer
    code_emit(ctx, "(");
    code_expr_tipo[expr->tipo](ctx, expr);
    code_emit(ctx, ")");
}
