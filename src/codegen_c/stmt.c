#include <stdio.h>
#include <stddef.h>

#include "ast/stmt.h"
#include "sym/core.h"
#include "codegen_c.h"
#include "string/view.h"
#include "generic_vec.h"

static void codegen_c_stmt_block(CodegenState *c, Stmt *stmt) {
    GenericVec *vec = stmt->as.block;
    codegen_emit(c, "{\n");
    for(size_t i = 0; i < vec->count; ++i)
        codegen_c_stmt(c, vec->contents[i]);
    codegen_emit(c, "}\n");
}

static void codegen_c_stmt_seja(CodegenState *c, Stmt *stmt) {
    SymbolId sym = stmt->as.seja.sym;
    if(st_get_categoria(&c->in.symbols, sym) == SYM_const)
        return; // não há necessidade de emitir essa instrução

    codegen_c_tipo(c, st_get_tipo(&c->in.symbols, sym));
    StringView name = st_get_name(&c->in.symbols, sym);
    codegen_emit(c, " " SV_FMT " = ", SV_ARG(name));
    codegen_c_expr(c, stmt->as.seja.expr);
}

static void codegen_c_stmt_atrib(CodegenState *c, Stmt *stmt) {
    codegen_c_lval(c, stmt->as.atrib.lval);
    codegen_emit(c, " = ");
    codegen_c_expr(c, stmt->as.atrib.expr);
}

static void codegen_c_stmt_se(CodegenState *c, Stmt *stmt) {
    codegen_emit(c, "if");
    codegen_c_expr(c, stmt->as.se.condition); // já inclui os parênteses
    codegen_c_stmt(c, stmt->as.se.then_do);
    if(stmt->as.se.else_do == NULL) return;
    codegen_emit(c, " else ");
    codegen_c_stmt(c, stmt->as.se.else_do);
}

static void codegen_c_stmt_escolha(CodegenState *c, Stmt *stmt) {
    codegen_emit(c, "switch(");
    codegen_c_lval(c, stmt->as.escolha.controle);
    codegen_emit(c, "){\n");

    GenericVec *casos = stmt->as.escolha.casos;
    for(size_t i = 0; i < casos->count; ++i)
        codegen_c_stmt(c, casos->contents[i]);
    codegen_emit(c, "}\n");
}

static void codegen_c_stmt_caso(CodegenState *c, Stmt *stmt) {
    Expr *cond = stmt->as.caso.condition;
    if(cond != NULL) {
        codegen_emit(c, "case ");
        codegen_c_expr(c, cond);
        codegen_emit(c, ":\n");
    } else codegen_emit(c, "default:\n");
    codegen_c_stmt(c, stmt->as.caso.then_do);
    codegen_emit(c, "break;\n");
}

static void codegen_c_stmt_enquanto(CodegenState *c, Stmt *stmt) {
    codegen_emit(c, "while");
    codegen_c_expr(c, stmt->as.enquanto.condition); // já inclui os parênteses
    codegen_c_stmt(c, stmt->as.enquanto.body);
}

static void codegen_c_stmt_para(CodegenState *c, Stmt *stmt) {
    SymbolId controle = stmt->as.para.controle;
    StringView name = st_get_name(&c->in.symbols, controle);
    codegen_emit(c, "for(size_t " SV_FMT " = ", SV_ARG(name));
    codegen_c_expr(c, stmt->as.para.init);
    codegen_emit(c, ";");

    codegen_c_expr(c, stmt->as.para.condition);
    codegen_emit(c, ";");
    codegen_c_stmt(c, stmt->as.para.post);
    codegen_emit(c, ")");
    codegen_c_stmt(c, stmt->as.para.body);
}

static void codegen_c_stmt_para_pascal(CodegenState *c, Stmt *stmt) {
    // A semântica do para estilo Pascal pode ser resumida por:
    // 'para i de a até b passo b' = 'para i = a; i < b; i = i + p'

    SymbolId controle = stmt->as.para_pascal.controle;
    StringView name = st_get_name(&c->in.symbols, controle);
    codegen_emit(c, "for(size_t " SV_FMT " = ", SV_ARG(name));
    codegen_c_expr(c, stmt->as.para_pascal.start);

    codegen_emit(c, "; " SV_FMT " < ", SV_ARG(name));
    codegen_c_expr(c, stmt->as.para_pascal.end);

    codegen_emit(c, "; " SV_FMT " += ", SV_ARG(name));
    codegen_c_expr(c, stmt->as.para_pascal.passo);
    codegen_c_stmt(c, stmt->as.para_pascal.body);
}

static void codegen_c_stmt_chega(CodegenState *c, Stmt *stmt) {
    codegen_emit(c, "break");
}

static void codegen_c_stmt_proximo(CodegenState *c, Stmt *stmt) {
    codegen_emit(c, "continue");
}

static void codegen_c_stmt_retorne(CodegenState *c, Stmt *stmt) {
    codegen_emit(c, "return ");
    codegen_c_expr(c, stmt->as.retorne);
}

static void codegen_c_stmt_func_call(CodegenState *c, Stmt *stmt) {
    codegen_c_call(c, stmt->as.func_call);
}

// -----------------------------------------------------------------------------

typedef void (*CodegenStmtFn)(CodegenState *c, Stmt *stmt);

static const CodegenStmtFn codegen_c_stmt_tipo[NUM_STATEMENTS] = {
# define X(name) [ STMT_##name ] = codegen_c_stmt_##name,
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

void codegen_c_stmt(CodegenState *c, Stmt *stmt) {
    if(stmt == NULL) return; // não deveria acontecer
    CodegenStmtFn fn = codegen_c_stmt_tipo[stmt->tipo];
    if(fn == NULL) return; // TEMP
    fn(c, stmt);
    // A linguagem C e suas consequências. NOTA inserir um ';' após blocos
    // poderia provocar erros. Por exemplo, 'if(0) {}; else {}' é um erro
    if(stmt->tipo != STMT_block) codegen_emit(c, ";\n");
}
