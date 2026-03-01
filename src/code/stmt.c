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

#include <assert.h>

#include "ast/lval.h"
#include "sym.h"
#include "code.h"
#include "tipos.h"

#include "sym/func.h"
#include "ast/stmt.h"

#include "string/view.h"
#include "string/core.h"

#include "utils/ptr_vec.h"

// Declarações e atribuições ---------------------------------------------------

static void code_stmt_seja(CodeContext *ctx, Stmt *stmt) {

    Symbol sym = stmt->as.seja.sym;
    Tipo t = st_get_tipo(&ctx->prog.syms, sym);
    StringView name = st_get_name(&ctx->prog.syms, sym);
    code_tipo(ctx, t, name);
    if(stmt->as.seja.expr != NULL) {
        code_emit(ctx, " = ");
        code_expr(ctx, stmt->as.seja.expr);
    }
}

static void code_stmt_estrut(CodeContext *ctx, Stmt *stmt) {
    Tipo t = st_get_tipo(&ctx->prog.syms, stmt->as.estrut);
    Fields *fs = &t.as.estrut->fields;
    StringView name = t.as.estrut->name;

    String buf;
    string_init(&buf);
    code_emit(ctx, "typedef struct {\n");
    for(Field f = 0; f < fs->count; ++f) {
        string_write(&buf, "f%d", f);
        Tipo t = fields_get_tipo(fs, f);
        code_emit(ctx, CODE_indent);
        code_tipo(ctx, t, string_get(&buf));
        code_emit(ctx, ";\n");
    }
    code_emit(ctx, "} %s", SV_fmt(name));
    string_free(&buf);
}

static void code_stmt_atrib(CodeContext *ctx, Stmt *stmt) {
    code_lval(ctx, stmt->as.atrib.lval);
    code_emit(ctx, " = ");
    code_expr(ctx, stmt->as.atrib.expr);
}

static void code_stmt_func_decl(CodeContext *ctx, Stmt *stmt) {
    Symbol sym = stmt->as.func_decl.sym;
    Tipo retorno    = st_get_tipo(&ctx->prog.syms, sym);
    StringView name = st_get_name(&ctx->prog.syms, sym);
    Params *params  = st_get_func_params(&ctx->prog.syms, sym);

    // Assinatura da função
    bool first = true;
    code_emit(ctx, "\n"); // estético
    code_tipo(ctx, retorno, name);
    code_emit(ctx, "(\n");
    for(int i = 0; i < params_get_count(params); ++i) {
        if(!first) code_emit(ctx, ",\n");
        else first = false;
        Tipo t          = params_get_tipo(params, i);
        StringView name = params_get_name(params, i);
        bool ref        = params_is_ref(params, i);

        code_emit(ctx, CODE_indent);
        if(ref) code_tipo_ptr(ctx, t, name);
        else code_tipo(ctx, t, name);
    }
    // Corpo (opcional)
    Stmt *body = stmt->as.func_decl.body;
    if(body == NULL) {
        code_emit(ctx, "\n);\n");
        return;
    }
    code_emit(ctx, "\n) ");
    code_stmt(ctx, body);
}

// Estruturas condicionais -----------------------------------------------------

static void code_stmt_se_senao(CodeContext *ctx, Stmt *stmt) {
    SeSenao s = stmt->as.se_senao;
    code_emit(ctx, "if");
    code_expr(ctx, s.cond); // já inclui os parênteses
    code_stmt(ctx, s.se);
    if(s.senao == NULL) return;
    code_emit(ctx, " else ");
    code_stmt(ctx, s.senao);
}

// Impressão de cada caso em um escolha-caso simples (condição vazia)
static void code_caso_simples(CodeContext *ctx, Stmt *stmt) {
    // TODO casos vazios. Não acredito que isso me escapou
    // NOTE essa questão dos casos vazios é um tanto complicada de resolver.
    // Uma lista de casos vazios com um único não vazio ao final deveria ser
    // compilada como um único if com uma condição que seja um OR de todas.
    // Posso revisitar isso no futuro, mas, por hora, vou deixar isso como
    // um bug conhecido...
    code_emit(ctx, "if");
    code_expr(ctx, stmt->as.caso.cond);
    code_stmt(ctx, stmt->as.caso.body);
}

// Impressão de cada caso em um escolha-caso de texto
static void code_caso_texto(CodeContext *ctx, Lval *lval, Stmt *stmt) {
    code_emit(ctx, "if(__perdiz_texto_eq(");
    code_lval(ctx, lval);
    code_emit(ctx, ", ");
    code_expr(ctx, stmt->as.caso.cond);
    code_emit(ctx, "))");
    code_stmt(ctx, stmt->as.caso.body);
}

static void code_stmt_escolha(CodeContext *ctx, Stmt *stmt) {
    if(stmt->as.escolha.lval == NULL) {
        // Escolha caso vazio é compilado como uma cadeia se-senão
        bool first = true;
        PtrVec *casos = stmt->as.escolha.casos;
        for(int i = 0; i < casos->count; ++i) {
            if(!first) code_emit(ctx, "else ");
            else first = false;
            code_caso_simples(ctx, casos->contents[i]);
        }
        if(stmt->as.escolha.padrao != NULL) {
            code_emit(ctx, "else");
            code_stmt(ctx, stmt->as.escolha.padrao);
        }
        return;
    }
    if(stmt->as.escolha.lval_dt == TIPO_texto) {
        // Cadeia se-senão empregando a função do prelúdio de comparação
        // de strings
        bool first = true;
        PtrVec *casos = stmt->as.escolha.casos;
        for(int i = 0; i < casos->count; ++i) {
            if(!first) code_emit(ctx, "else ");
            else first = false;
            code_caso_texto(ctx, stmt->as.escolha.lval, casos->contents[i]);
        }
        if(stmt->as.escolha.padrao != NULL) {
            code_emit(ctx, "else");
            code_stmt(ctx, stmt->as.escolha.padrao);
        }
        return;
    }

    code_emit(ctx, "switch(");
    code_lval(ctx, stmt->as.escolha.lval);
    code_emit(ctx, "){\n");

    PtrVec *casos = stmt->as.escolha.casos;
    for(int i = 0; i < casos->count; ++i)
        code_stmt(ctx, casos->contents[i]);
    if(stmt->as.escolha.padrao != NULL) {
        code_emit(ctx, "default:\n");
        code_stmt(ctx, stmt->as.escolha.padrao);
    }
    code_emit(ctx, "}");
}

static void code_stmt_caso(CodeContext *ctx, Stmt *stmt) {
    code_emit(ctx, "case ");
    code_expr(ctx, stmt->as.caso.cond);
    code_emit(ctx, ": ");
    if(stmt->as.caso.body != NULL) {
        code_stmt(ctx, stmt->as.caso.body);
        code_emit(ctx, "break");
    }
}

// Estruturas de repetição -----------------------------------------------------

static void code_stmt_enquanto(CodeContext *ctx, Stmt *stmt) {
    ctx->loop_depth += 1;
    code_emit(ctx, "while");
    code_expr(ctx, stmt->as.enquanto.cond); // já inclui os parênteses
    code_stmt(ctx, stmt->as.enquanto.body);
    ctx->loop_depth -= 1;
}

static void code_stmt_para(CodeContext *ctx, Stmt *stmt) {
    ctx->loop_depth += 1;
    Symbol i = stmt->as.para.i;
    StringView name = st_get_name(&ctx->prog.syms, i);
    code_emit(ctx, "for(int32_t %s = ", SV_fmt(name));
    code_expr(ctx, stmt->as.para.init);
    code_emit(ctx, ";");

    code_expr(ctx, stmt->as.para.cond);
    code_emit(ctx, ";");
    code_stmt(ctx, stmt->as.para.post);
    code_emit(ctx, ")");
    code_stmt(ctx, stmt->as.para.body);
    ctx->loop_depth -= 1;
}

static void code_stmt_para_pascal(CodeContext *ctx, Stmt *stmt) {
    ctx->loop_depth += 1;
    // A semântica do para estilo Pascal pode ser resumida por:
    // 'para i de a até b passo b' = 'para i = a; i < b; i = i + p'
    ParaPascal para = stmt->as.para_pascal;

    StringView name = st_get_name(&ctx->prog.syms, para.i);
    code_emit(ctx, "for(int32_t %s = ", SV_fmt(name));
    code_expr(ctx, para.start);

    code_emit(ctx, "; %s < ", SV_fmt(name));
    code_expr(ctx, para.end);

    code_emit(ctx, "; %s += ", SV_fmt(name));
    if(para.passo != NULL) code_expr(ctx, para.passo);
    else code_emit(ctx, "1"); // passo padrão
    code_emit(ctx, ") ");
    code_stmt(ctx, para.body);
    ctx->loop_depth -= 1;
}

// Laço para-cada --------------------------------------------------------------

#define CTRL CODE_pre "i%d_%d"

static void code_stmt_para_cada_r(CodeContext *ctx, Stmt *stmt) {
    /* Essa não é exatamente uma instrução por si só; a geração de cada regra
     * não se dá de forma independente no código de saída. Por isso, essa
     * função não deveria ser invocada em nenhum momento
     */
    assert(false && "[?] Regra de para cada fora de um para cada");
}

static void regra_decl(CodeContext *ctx, Stmt *s, int i) {
    assert(s->tipo == STMT_para_cada_r);

    bool rev = s->as.para_cada_r.reverso;
    code_emit(ctx, CTRL " = ", ctx->loop_depth, i);
    if(rev) {
        code_lval(ctx, s->as.para_cada_r.lval);
        code_emit(ctx, ".len");
    } else code_emit(ctx, "0");
}

static void regra_cond(CodeContext *ctx, Stmt *s, int i) {
    assert(s->tipo == STMT_para_cada_r);

    bool rev = s->as.para_cada_r.reverso;
    if(!rev) {
        code_emit(ctx, CTRL, ctx->loop_depth, i);
        code_emit(ctx, " < ");
        code_lval(ctx, s->as.para_cada_r.lval);
        code_emit(ctx, ".len");
    } else {
        code_emit(ctx, "(" CTRL " = " CODE_pre "prevch32(",
                ctx->loop_depth, i);
        code_lval(ctx, s->as.para_cada_r.lval);
        code_emit(ctx, ", " CTRL ")) >= 0",
                ctx->loop_depth, i);
    }
}

static void regra_post(CodeContext *ctx, Stmt *s, int i, bool *first) {
    assert(s->tipo == STMT_para_cada_r);

    bool rev = s->as.para_cada_r.reverso;
    if(rev) return; // sem pós-instrução
    if(!*first) code_emit(ctx, ", ");
    else *first = true;
    code_emit(ctx, CTRL " += " CODE_pre "len_utf8(", ctx->loop_depth, i);
    code_lval(ctx, s->as.para_cada_r.lval);
    code_emit(ctx, ", " CTRL ")", ctx->loop_depth, i);
}

static void regra_iter_decl(CodeContext *ctx, Stmt *s, int i) {
    assert(s->tipo == STMT_para_cada_r);

    Symbol sym = s->as.para_cada_r.i;
    Tipo iter_t = st_get_tipo(&ctx->prog.syms, sym);
    StringView name = st_get_name(&ctx->prog.syms, sym);
    Lval *lval = s->as.para_cada_r.lval;

    code_tipo(ctx, iter_t, name);
    code_emit(ctx, " = ");
    code_emit(ctx, CODE_pre "getch32(");
    code_lval(ctx, lval);
    code_emit(ctx, ", " CTRL ");\n", ctx->loop_depth, i);
}

static void code_stmt_para_cada(CodeContext *ctx, Stmt *stmt) {
    ctx->loop_depth += 1;
    code_emit(ctx, "for(__perdiz_size ");
    PtrVec *regras = stmt->as.para_cada.regras;

    // Declaração das variáveis de controle
    bool first = true;
    for(int i = 0; i < regras->count; ++i) {
        if(!first) code_emit(ctx, ", ");
        else first = false;
        regra_decl(ctx, regras->contents[i], i);
    }

    // Condições de parada
    first = true;
    code_emit(ctx, "; ");
    for(int i = 0; i < regras->count; ++i) {
        if(!first) code_emit(ctx, " && ");
        else first = false;
        regra_cond(ctx, regras->contents[i], i);
    }

    // Pós-instruções
    first = true;
    code_emit(ctx, "; ");
    for(int i = 0; i < regras->count; ++i)
        regra_post(ctx, regras->contents[i], i, &first);

    // Declaração das variáveis de iteração
    code_emit(ctx, ") {\n");
    for(int i = 0; i < regras->count; ++i)
        regra_iter_decl(ctx, regras->contents[i], i);

    // Corpo do laço
    code_stmt(ctx, stmt->as.para_cada.body);
    code_emit(ctx, "}\n");
    ctx->loop_depth -= 1;
}

#undef CTRL

// Outras instruções -----------------------------------------------------------

static void code_stmt_block(CodeContext *ctx, Stmt *stmt) {
    PtrVec *vec = stmt->as.block.stmts;
    if(stmt->as.block.scope) code_emit(ctx, "{\n");
    for(int i = 0; i < vec->count; ++i) {
        code_stmt(ctx, vec->contents[i]);
    }
    if(stmt->as.block.scope) code_emit(ctx, "}\n");
}

static void code_stmt_pare(CodeContext *ctx, Stmt *stmt) {
    code_emit(ctx, "break");
}

static void code_stmt_continue(CodeContext *ctx, Stmt *stmt) {
    code_emit(ctx, "continue");
}

static void code_stmt_retorne(CodeContext *ctx, Stmt *stmt) {
    code_emit(ctx, "return ");
    code_expr(ctx, stmt->as.retorne);
}

static void code_stmt_func(CodeContext *ctx, Stmt *stmt) {
    const Params *p = st_get_func_params(&ctx->prog.syms, stmt->as.func.sym);
    code_call(ctx, stmt->as.func, p);
}

// -----------------------------------------------------------------------------

typedef void (*CodegenStmtFn)(CodeContext *ctx, Stmt *stmt);

static const CodegenStmtFn code_stmt_tipo[NUM_STATEMENTS] = {
# define X(name) [ STMT_##name ] = code_stmt_##name,
    LIST_stmts
# undef X
};

void code_stmt(CodeContext *ctx, Stmt *stmt) {
    if(stmt == NULL) return; // não deveria acontecer
    CodegenStmtFn fn = code_stmt_tipo[stmt->tipo];
    if(fn == NULL) return; // TEMP
    fn(ctx, stmt);
    // A linguagem C e suas consequências. NOTA inserir um ';' após blocos
    // poderia provocar erros. Por exemplo, 'if(0) {}; else {}' é um erro
    // Para fins estéticos, outras instruções também não levam ';'
    switch(stmt->tipo) {
    case STMT_block:
    case STMT_func_decl:
    case STMT_enquanto:
    case STMT_se_senao:
    case STMT_escolha:
    case STMT_para:
    case STMT_para_pascal:
    case STMT_para_cada:
        break;
    default:
        code_emit(ctx, ";\n");
    }
}
