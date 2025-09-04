/*
Esse arquivo é parte do compilador da linguagem perdiz.
Copyright (C) 2025  Eduardo Antunes S. Vieira <eduardoantunes986@gmail.com>

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include <inttypes.h>

#include "code.h"
#include "sym.h"
#include "sym/func.h"
#include "tipos.h"
#include "ast/expr.h"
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
    [ BINOP_idiv       ] = "/"  ,
    [ BINOP_mod        ] = "%"  ,
    [ BINOP_less       ] = "<"  ,
    [ BINOP_less_eq    ] = "<=" ,
    [ BINOP_greater    ] = ">"  ,
    [ BINOP_greater_eq ] = ">=" ,
    [ BINOP_eq         ] = "==" ,
    [ BINOP_ne         ] = "!=" ,
    [ BINOP_disj       ] = "||" ,
    [ BINOP_conj       ] = "&&" ,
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
    code_emit(ctx, CODE_pre "make_texto(\"%s\")", SV_fmt(expr->as.texto));
}

static void code_expr_lval(CodeContext *ctx, Expr *expr) {
    code_lval(ctx, expr->as.lval);
}

static void code_expr_unaria(CodeContext *ctx, Expr *expr) {
    code_emit(ctx, "%s", unop_codegen_text[expr->as.unaria.op]);
    code_expr(ctx, expr->as.unaria.rhs);
}

static void code_expr_binaria(CodeContext *ctx, Expr *expr) {
    const char *op = binop_codegen_text[expr->as.binaria.op];
    switch(expr->as.binaria.op) {
    case BINOP_div:
        code_emit(ctx, "(double)");
        code_expr(ctx, expr->as.binaria.lhs);
        code_emit(ctx, "/(double)");
        code_expr(ctx, expr->as.binaria.rhs);
        break;
    case BINOP_idiv:
        code_emit(ctx, "(int)");
        code_expr(ctx, expr->as.binaria.lhs);
        code_emit(ctx, "/(int)");
        code_expr(ctx, expr->as.binaria.rhs);
        break;

    case BINOP_eq:
        if(expr->as.binaria.lhs->dt == TIPO_texto
                && expr->as.binaria.rhs->dt == TIPO_texto) {
            code_emit(ctx, "__perdiz_texto_eq(");
            code_expr(ctx, expr->as.binaria.lhs);
            code_emit(ctx, ", ");
            code_expr(ctx, expr->as.binaria.rhs);
            code_emit(ctx, ")");
            break;
        }
        // fallthrough
    default:
        code_expr(ctx, expr->as.binaria.lhs);
        code_emit(ctx, "%s", op);
        code_expr(ctx, expr->as.binaria.rhs);
        break;
    }
}

static void code_expr_tipo_conv(CodeContext *ctx, Expr *expr) {
    Tipo tipo = expr->as.tipo_conv.tipo;
    code_tipo_cast(ctx, tipo);
    code_expr(ctx, expr->as.tipo_conv.lhs);
}

static void code_expr_func(CodeContext *ctx, Expr *expr) {
    const Params *p = st_get_func_params(&ctx->prog.syms, expr->as.func.sym);
    code_call(ctx, expr->as.func, p);
}

static void code_expr_vetor(CodeContext *ctx, Expr *expr) {
    bool first = true;
    code_emit(ctx, "{");
    for(int i = 0; i < expr->as.vetor->count; ++i) {
        if(!first) code_emit(ctx, ", ");
        else first = false;
        code_expr(ctx, expr->as.vetor->contents[i]);
    }
    code_emit(ctx, "}");
}

static void code_expr_estrut(CodeContext *ctx, Expr *expr) {
    bool first = true;
    code_emit(ctx, "{");
    for(int i = 0; i < expr->as.estrut->count; ++i) {
        if(!first) code_emit(ctx, ", ");
        else first = false;
        // Os campos já estão devidamente ordenados
        code_expr(ctx, expr->as.estrut->contents[i]);
    }
    code_emit(ctx, "}");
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
    // Parênteses ao redor de toda expressão só não podem ser inseridos
    // no caso de literais com {}. O C não aceita isso sabe-se lá porque
    bool parens = (expr->tipo != EXPR_vetor && expr->tipo != EXPR_estrut);

    if(parens) code_emit(ctx, "(");
    code_expr_tipo[expr->tipo](ctx, expr);
    if(parens) code_emit(ctx, ")");
}
