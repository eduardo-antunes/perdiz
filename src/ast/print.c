#include <stddef.h>
#include <stdio.h>

#include "ansi.h"
#include "ast/lval.h"
#include "generic_vec.h"

#include "sym/core.h"
#include "ast/core.h"
#include "tipos.h"

#define COLOR_ast COLOR_green

static void expr_print(const Expr *, int);
static void lval_print(const Lval *, int);
static void stmt_print(const Stmt *, int);

static void print_indent(int n) {
    static const char *indent_str = "  ";
    for(int i = 0; i < n; ++i) printf("%s", indent_str);
}

static void func_call_print(FunCall func_call, int n) {
    if(func_call.sym == NO_SYMBOL) {
        printf("chama-função $-1\n");
        return;
    }
    printf(COLOR_ast "chama-função " COLOR_reset "$" SYM_FMT
            COLOR_ast ":\n" COLOR_reset, func_call.sym);

    Args *args = func_call.args;
    for(size_t i = 0; i < args->count; ++i) {
        if(args->contents[i].ref) lval_print(args->contents[i].as.ref, n + 1);
        else expr_print(args->contents[i].as.val, n + 1);
    }
}

// -----------------------------------------------------------------------------

typedef void (*ExprPrinter)(const Expr *, int);

static void expr_inteiro_print(const Expr *expr, int n) {
    printf("%" PRId64 "\n", expr->as.inteiro);
}

static void expr_real_print(const Expr *expr, int n) {
    printf("%g\n", expr->as.real);
}

static void expr_logico_print(const Expr *expr, int n) {
    printf("%s\n", expr->as.logico ? "verdadeiro" : "falso");
}

static void expr_texto_print(const Expr *expr, int n) {
    StringView str = expr->as.texto;
    if(str.text == NULL) {
        printf("<string-nula>\n");
        return;
    }
    printf("\"" SV_FMT "\"\n", SV_ARG(str));
}

static void expr_carac_print(const Expr *expr, int n) {
    char enc[5];
    unicode_encode_utf8(expr->as.carac, enc);
    printf("'%s'\n", enc);
}

static void expr_ref_print(const Expr *expr, int n) {
    lval_print(expr->as.ref, n);
}

static void expr_call_print(const Expr *expr, int n) {
    func_call_print(expr->as.call, n);
}

static void expr_vetor_print(const Expr *expr, int n) {
    if(expr->as.vetor == NULL || expr->as.vetor->count == 0) {
        printf(COLOR_ast "vetor" COLOR_reset "[0]\n");
        return;
    }
    printf(COLOR_ast "vetor" COLOR_reset "[%zu]"
            COLOR_ast ":\n" COLOR_reset, expr->as.vetor->count);
    for(size_t i = 0; i < expr->as.vetor->count; ++i)
        expr_print((Expr *) expr->as.vetor->contents[i], n + 1);
}

static void expr_estrutura_print(const Expr *expr, int n) {
    printf(COLOR_ast "estrutura-literal:\n" COLOR_reset);
    if(expr->as.estrut == NULL) return;
    for(size_t i = 0; i < expr->as.estrut->count; ++i)
        expr_print((Expr *) expr->as.estrut->contents[i], n + 1);
}

static void expr_unaria_print(const Expr *expr, int n) {
    printf(COLOR_ast "%s:\n" COLOR_reset, unop_text[expr->as.unaria.op]);
    expr_print(expr->as.unaria.rhs, n + 1);
}

static void expr_binaria_print(const Expr *expr, int n) {
    printf(COLOR_ast "%s:\n" COLOR_reset, binop_text[expr->as.binaria.op]);
    expr_print(expr->as.binaria.lhs, n + 1);
    expr_print(expr->as.binaria.rhs, n + 1);
}

static void expr_tipo_conv_print(const Expr *expr, int n) {
    printf(COLOR_ast "conversão-tipo:\n" COLOR_reset);
    expr_print(expr->as.tipo_conv.expr, n + 1);
    print_indent(n + 1);
    tipo_print(stdout, expr->as.tipo_conv.tipo);
    printf("\n");
}

// -----------------------------------------------------------------------------

typedef void (*LvalPrinter)(const Lval *lval, int n);

static void lval_symbol_print(const Lval *lval, int n) {
    if(lval->as.sym == NO_SYMBOL) printf("$-1\n");
    else printf("$" SYM_FMT "\n", lval->as.sym);
}

static void lval_arr_position_print(const Lval *lval, int n) {
    printf(COLOR_ast "acesso-vetor:\n" COLOR_reset);
    lval_print(lval->as.arr_position.arr,   n + 1);
    expr_print(lval->as.arr_position.index, n + 1);
}

static void lval_field_access_print(const Lval *lval, int n) {
    printf(COLOR_ast "acesso-estrutura:\n" COLOR_reset);
    lval_print(lval->as.field_access.estrutura, n + 1);
    print_indent(n + 1);
    printf("@%" PRId64 "\n", lval->as.field_access.field);
}

// -----------------------------------------------------------------------------

typedef void (*StmtPrinter)(const Stmt *stmt, int n);

static void stmt_block_print(const Stmt *stmt, int n) {
    int inc = (n > 0) ? 1 : 0;
    if(n > 0) printf(COLOR_ast "faça:\n" COLOR_reset);
    for(size_t i = 0; i < stmt->as.block->count; ++i)
        stmt_print((Stmt *) stmt->as.block->contents[i], n + inc);
}

static void stmt_seja_print(const Stmt *stmt, int n) {
    printf(COLOR_ast "seja " COLOR_reset "$" SYM_FMT
            COLOR_ast ":\n" COLOR_reset, stmt->as.seja.sym);
    expr_print(stmt->as.seja.expr, n + 1);
}

static void stmt_atrib_print(const Stmt *stmt, int n) {
    printf(COLOR_ast "atribui:\n" COLOR_reset);
    lval_print(stmt->as.atrib.lval, n + 1);
    expr_print(stmt->as.atrib.expr, n + 1);
}

static void stmt_se_print(const Stmt *stmt, int n) {
    printf(COLOR_ast "se:\n" COLOR_reset);
    expr_print(stmt->as.se.condition, n + 1);
    stmt_print(stmt->as.se.then_do,   n + 1);

    if(stmt->as.se.else_do != NULL)
        stmt_print(stmt->as.se.else_do, n + 1);
}

static void stmt_caso_print(const Stmt *stmt, int n) {
    bool padrao = (stmt->as.caso.condition == NULL);
    const char *name = padrao ? "padrão" : "caso";
    printf(COLOR_ast "%s:\n" COLOR_reset, name);

    if(!padrao) expr_print(stmt->as.caso.condition, n + 1);
    stmt_print(stmt->as.caso.then_do,               n + 1);
}

static void stmt_escolha_print(const Stmt *stmt, int n) {
    printf(COLOR_ast "escolha:\n" COLOR_reset);
    lval_print(stmt->as.escolha.controle, n + 1);
    GenericVec *vec = stmt->as.escolha.casos;
    for(size_t i = 0; i < vec->count; ++i)
        stmt_print((Stmt *) vec->contents[i], n + 1);
}

static void stmt_enquanto_print(const Stmt *stmt, int n) {
    printf(COLOR_ast "enquanto:\n" COLOR_reset);
    expr_print(stmt->as.enquanto.condition, n + 1);
    stmt_print(stmt->as.enquanto.body,      n + 1);
}

static void stmt_para_print(const Stmt *stmt, int n) {
    printf(COLOR_ast "para " COLOR_reset "$" SYM_FMT
            COLOR_ast ":\n" COLOR_reset, stmt->as.para.controle);
    expr_print(stmt->as.para.init,      n + 1);
    expr_print(stmt->as.para.condition, n + 1);
    stmt_print(stmt->as.para.post,      n + 1);
    stmt_print(stmt->as.para.body,      n + 1);
}

static void stmt_para_pascal_print(const Stmt *stmt, int n) {
    printf(COLOR_ast "para_pascal " COLOR_reset "$" SYM_FMT
            COLOR_ast ":\n" COLOR_reset, stmt->as.para_pascal.controle);
    expr_print(stmt->as.para_pascal.start, n + 1);
    expr_print(stmt->as.para_pascal.end,   n + 1);
    expr_print(stmt->as.para_pascal.passo, n + 1);
    stmt_print(stmt->as.para_pascal.body,  n + 1);
}

static void stmt_para_cada_print(const Stmt *stmt, int n) {
    printf(COLOR_ast "para_cada " COLOR_reset "$" SYM_FMT
            COLOR_ast ":\n" COLOR_reset, stmt->as.para_cada.iter_sym);
    expr_print(stmt->as.para_cada.collection, n + 1);
    stmt_print(stmt->as.para_cada.body,       n + 1);
}

static void stmt_chega_print(const Stmt *stmt, int n) {
    printf(COLOR_ast "chega\n" COLOR_reset);
}

static void stmt_proximo_print(const Stmt *stmt, int n) {
    printf(COLOR_ast "próximo\n" COLOR_reset);
}

static void stmt_retorne_print(const Stmt *stmt, int n) {
    printf(COLOR_ast "retorne:\n" COLOR_reset);
    expr_print(stmt->as.retorne, n + 1);
}

static void stmt_func_decl_print(const Stmt *stmt, int n) {
    printf(COLOR_ast "declara-função " COLOR_reset "$" SYM_FMT
            COLOR_ast ":\n" COLOR_reset, stmt->as.func_decl.sym);
    stmt_print(stmt->as.func_decl.body, n + 1);
}

static void stmt_func_call_print(const Stmt *stmt, int n) {
    func_call_print(stmt->as.func_call, n);
}

static void stmt_estrutura_print(const Stmt *stmt, int n) {
    printf(COLOR_ast "declara-estrutura " COLOR_reset "$" SYM_FMT "\n",
            stmt->as.estrutura);
}

// -----------------------------------------------------------------------------

static const ExprPrinter expr_tipo_print[NUM_EXPR] = {
# define X(name) [ EXPR_##name ] = expr_##name##_print,
    LIST_OF_EXPRS
# undef X
};

static const LvalPrinter lval_tipo_print[NUM_LVAL] = {
# define X(name) [ LVAL_##name ] = lval_##name##_print,
    LIST_OF_LVALS
# undef X
};

static const StmtPrinter stmt_tipo_print[NUM_STATEMENTS] = {
# define X(name) [ STMT_##name ] = stmt_##name##_print,
    LIST_OF_STATEMENTS
# undef X
};

static void expr_print(const Expr *expr, int n) {
    if(expr == NULL) return;
    if(expr->tipo != EXPR_ref) print_indent(n);
    expr_tipo_print[expr->tipo](expr, n);
}

static void lval_print(const Lval *lval, int n) {
    if(lval == NULL) return;
    print_indent(n);
    lval_tipo_print[lval->tipo](lval, n);
}

static void stmt_print(const Stmt *stmt, int n) {
    if(stmt == NULL) return;
    print_indent(n);
    stmt_tipo_print[stmt->tipo](stmt, n);
}

// -----------------------------------------------------------------------------

void ast_print(const Ast *ast) {
    stmt_print(ast->program, 0);
}
