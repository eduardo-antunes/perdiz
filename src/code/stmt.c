#include <stdio.h>
#include <stddef.h>

#include "sym.h"
#include "code.h"
#include "ast/stmt.h"
#include "string/view.h"
#include "utils/ptr_vec.h"

static void code_stmt_block(CodeContext *ctx, Stmt *stmt) {
    PtrVec *vec = stmt->as.block;
    code_emit(ctx, "{\n");
    for(size_t i = 0; i < vec->count; ++i)
        code_stmt(ctx, vec->contents[i]);
    code_emit(ctx, "}\n");
}

static void code_stmt_seja(CodeContext *ctx, Stmt *stmt) {
    Symbol sym = stmt->as.seja.sym;
    if(st_get_categoria(&ctx->prog.syms, sym) == SYM_const)
        return; // não há necessidade de emitir essa instrução

    code_tipo(ctx, st_get_tipo(&ctx->prog.syms, sym));
    StringView name = st_get_name(&ctx->prog.syms, sym);
    code_emit(ctx, " " SV_FMT " = ", SV_ARG(name));
    code_expr(ctx, stmt->as.seja.expr);
}

static void code_stmt_atrib(CodeContext *ctx, Stmt *stmt) {
    code_lval(ctx, stmt->as.atrib.lval);
    code_emit(ctx, " = ");
    code_expr(ctx, stmt->as.atrib.expr);
}

static void code_stmt_se(CodeContext *ctx, Stmt *stmt) {
    code_emit(ctx, "if");
    code_expr(ctx, stmt->as.se.condition); // já inclui os parênteses
    code_stmt(ctx, stmt->as.se.then_do);
    if(stmt->as.se.else_do == NULL) return;
    code_emit(ctx, " else ");
    code_stmt(ctx, stmt->as.se.else_do);
}

static void code_stmt_escolha(CodeContext *ctx, Stmt *stmt) {
    code_emit(ctx, "switch(");
    code_lval(ctx, stmt->as.escolha.controle);
    code_emit(ctx, "){\n");

    PtrVec *casos = stmt->as.escolha.casos;
    for(size_t i = 0; i < casos->count; ++i)
        code_stmt(ctx, casos->contents[i]);
    code_emit(ctx, "}\n");
}

static void code_stmt_caso(CodeContext *ctx, Stmt *stmt) {
    Expr *cond = stmt->as.caso.condition;
    if(cond != NULL) {
        code_emit(ctx, "case ");
        code_expr(ctx, cond);
        code_emit(ctx, ":\n");
    } else code_emit(ctx, "default:\n");
    code_stmt(ctx, stmt->as.caso.then_do);
    code_emit(ctx, "break;\n");
}

static void code_stmt_enquanto(CodeContext *ctx, Stmt *stmt) {
    code_emit(ctx, "while");
    code_expr(ctx, stmt->as.enquanto.condition); // já inclui os parênteses
    code_stmt(ctx, stmt->as.enquanto.body);
}

static void code_stmt_para(CodeContext *ctx, Stmt *stmt) {
    Symbol controle = stmt->as.para.controle;
    StringView name = st_get_name(&ctx->prog.syms, controle);
    code_emit(ctx, "for(size_t " SV_FMT " = ", SV_ARG(name));
    code_expr(ctx, stmt->as.para.init);
    code_emit(ctx, ";");

    code_expr(ctx, stmt->as.para.condition);
    code_emit(ctx, ";");
    code_stmt(ctx, stmt->as.para.post);
    code_emit(ctx, ")");
    code_stmt(ctx, stmt->as.para.body);
}

static void code_stmt_para_pascal(CodeContext *ctx, Stmt *stmt) {
    // A semântica do para estilo Pascal pode ser resumida por:
    // 'para i de a até b passo b' = 'para i = a; i < b; i = i + p'

    Symbol controle = stmt->as.para_pascal.controle;
    StringView name = st_get_name(&ctx->prog.syms, controle);
    code_emit(ctx, "for(size_t " SV_FMT " = ", SV_ARG(name));
    code_expr(ctx, stmt->as.para_pascal.start);

    code_emit(ctx, "; " SV_FMT " < ", SV_ARG(name));
    code_expr(ctx, stmt->as.para_pascal.end);

    code_emit(ctx, "; " SV_FMT " += ", SV_ARG(name));
    code_expr(ctx, stmt->as.para_pascal.passo);
    code_stmt(ctx, stmt->as.para_pascal.body);
}

static void code_stmt_chega(CodeContext *ctx, Stmt *stmt) {
    code_emit(ctx, "break");
}

static void code_stmt_proximo(CodeContext *ctx, Stmt *stmt) {
    code_emit(ctx, "continue");
}

static void code_stmt_retorne(CodeContext *ctx, Stmt *stmt) {
    code_emit(ctx, "return ");
    code_expr(ctx, stmt->as.retorne);
}

static void code_stmt_func_call(CodeContext *ctx, Stmt *stmt) {
    code_call(ctx, stmt->as.func_call);
}

// -----------------------------------------------------------------------------

typedef void (*CodegenStmtFn)(CodeContext *ctx, Stmt *stmt);

static const CodegenStmtFn code_stmt_tipo[NUM_STATEMENTS] = {
# define X(name) [ STMT_##name ] = code_stmt_##name,
    X(block)
    X(seja)
    X(atrib)
    X(se)
    X(escolha)
    X(caso)
    X(enquanto)
    X(para)
    X(para_pascal)
    // TODO para_cada
    X(chega)
    X(proximo)
    X(retorne)
    // TODO func_decl, estrutura
    X(func_call)
    NULL,
# undef X
};

void code_stmt(CodeContext *ctx, Stmt *stmt) {
    if(stmt == NULL) return; // não deveria acontecer
    CodegenStmtFn fn = code_stmt_tipo[stmt->tipo];
    if(fn == NULL) return; // TEMP
    fn(ctx, stmt);
    // A linguagem C e suas consequências. NOTA inserir um ';' após blocos
    // poderia provocar erros. Por exemplo, 'if(0) {}; else {}' é um erro
    if(stmt->tipo != STMT_block) code_emit(ctx, ";\n");
}
