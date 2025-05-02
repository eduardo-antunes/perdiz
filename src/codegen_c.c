#include <stddef.h>
#include <stdio.h>
#include <stdarg.h>
#include <inttypes.h>

#include "ast/expr.h"
#include "ast/lval.h"
#include "fields.h"
#include "mod.h"
#include "operators.h"
#include "string/view.h"
#include "sym/core.h"
#include "tipos.h"
#include "codegen_c.h"

typedef struct {
    Mod in;
    FILE *out;
} CodegenState;

static void codegen_state_init(CodegenState *c, Mod in, FILE *out) {
    c->in = in;
    c->out = out;
}

// Emite código para o arquivo de saída, mesmo uso do printf
static void codegen_emit(CodegenState *c, const char *format, ...) {
    va_list args;
    va_start(args, format);
    vfprintf(c->out, format, args);
    va_end(args);
}

static void codegen_c_expr(CodegenState *c, Expr *expr);
static void codegen_c_lval(CodegenState *c, Lval *lval);

// -----------------------------------------------------------------------------

// Emissão de código para chamadas de função e tipos

static const char *tipo_codegen_text[] = {
    [ TIPO_inteiro ] = "int64_t"      ,
    [ TIPO_real    ] = "double"       ,
    [ TIPO_logico  ] = "bool"         ,
    [ TIPO_texto   ] = "const char *" , // NOTA isso vai ficar mais complexo
    [ TIPO_carac   ] = "unsigned"     , // NOTA isso vai ficar mais complexo
    [ TIPO_vazio   ] = "void"         ,
};

static void codegen_c_args(CodegenState *c, Args *args) {
    for(size_t i = 0; i < args->count; ++i) {
        if(args->contents[i].ref)
            codegen_c_lval(c, args->contents[i].as.ref);
        else codegen_c_expr(c, args->contents[i].as.val);
        codegen_emit(c, ",");
    }
}

static void codegen_c_call(CodegenState *c, FunCall call) {
    StringView name = st_get_name(&c->in.symbols, call.sym);
    codegen_emit(c, SV_FMT "(", SV_ARG(name));
    codegen_c_args(c, call.args);
    codegen_emit(c, ")");
}

static void codegen_c_tipo(CodegenState *c, Tipo tipo) {
    switch(tipo.cat) {
        case CAT_simples:
            codegen_emit(c, "%s", tipo_codegen_text[tipo.as.simples]);
            break;
        case CAT_vetor:
            codegen_c_tipo(c, tipo.as.vetor->interno);
            codegen_emit(c, "*");
            break;
        case CAT_vs:
            codegen_emit(c, "%s", tipo_codegen_text[tipo.as.vs.interno]);
            codegen_emit(c, "*");
            break;
        case CAT_estrut:
            codegen_emit(c, SV_FMT, SV_ARG(tipo.as.estrutura->name));
            break;
    }
}

// -----------------------------------------------------------------------------

// Emissão de código para expressões

typedef void (*CodegenExprFn)(CodegenState *c, Expr *expr);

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
    codegen_emit(c, "%" PRId64, expr->as.inteiro);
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

typedef void (*CodegenLvalFn)(CodegenState *c, Lval *lval);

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

static const CodegenExprFn codegen_c_expr_tipo[NUM_EXPR] = {
# define X(name) [ EXPR_##name ] = codegen_c_expr_##name,
    LIST_OF_EXPRS
# undef X
};

static const CodegenLvalFn codegen_c_lval_tipo[NUM_LVAL] = {
# define X(name) [ LVAL_##name ] = codegen_c_lval_##name,
    LIST_OF_LVALS
# undef X
};

void codegen_c_expr(CodegenState *c, Expr *expr) {
    if(expr == NULL) return;
    codegen_emit(c, "(");
    codegen_c_expr_tipo[expr->tipo](c, expr);
    codegen_emit(c, ")");
}

static void codegen_c_lval(CodegenState *c, Lval *lval) {
    if(lval == NULL) return;
    codegen_c_lval_tipo[lval->tipo](c, lval);
}

// -----------------------------------------------------------------------------

static void codegen_c_prelude(CodegenState *c) {
    codegen_emit(c,
            "#include <stdio.h>\n"
            "#include <math.h>\n"
            "#include <stdbool.h>\n"
            "#include <inttypes.h>\n"
            "int main() {\n");
}

static void codegen_c_epilogue(CodegenState *c) {
    codegen_emit(c,
            "return 0;\n"
            "}\n");
}

void codegen_c(Mod in, FILE *out) {
    CodegenState c;
    codegen_state_init(&c, in, out);
    Expr *e = (Expr*) mod_root(&in);

    codegen_c_prelude(&c);
    codegen_c_expr(&c, e);
    codegen_emit(&c, ";\n");
    codegen_c_epilogue(&c);
}
