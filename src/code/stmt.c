#include "sym.h"
#include "code.h"
#include "tipos.h"

#include "ast/stmt.h"
#include "ast/lval.h"
#include "sym/params.h"

#include "string/view.h"
#include "string/core.h"

#include "utils/vec32.h"
#include "utils/ptr_vec.h"

// Emite variáveis auxiliares contendo os tamanhos de um vetor em cada uma de
// suas dimensões. Pode ser usado para variáveis de fato ou para parâmetros.
// Isso pode parecer ao leitor desavisado como algo desnecessariamente complexo,
// mas é necessário para o correto funcionamento do para-cada, e a alternativa
// é muito mais complicada
static void emit_size_decl(CodeContext *ctx, Tipo t, StringView name,
        bool params) {
    int depth = 0;
    bool done = false;
    const char *sep = params ? ", " : ";\n";
    while(!done) {
        switch(t.cat) {
            case CAT_vetor:
                code_emit(ctx, "%ssize_t "
                        CODE_prefix "%s_n%d",
                        sep, SV_fmt(name),
                        depth);
                // TODO essa parte aqui precisa se tornar mais complexa
                if(!params) code_emit(ctx, " = %d", t.as.vetor->tam);
                t = t.as.vetor->interno;
                break;
            case CAT_vs:
                code_emit(ctx, "%ssize_t "
                        CODE_prefix "%s_n%d",
                        sep, SV_fmt(name),
                        depth);
                // TODO essa parte aqui precisa se tornar mais complexa
                if(!params) code_emit(ctx, " = %d", t.as.vs.tam);
                // fallthrough
            default:
                done = true;
        }
        depth += 1;
    }
}

// Declarações e atribuições ---------------------------------------------------

static void code_stmt_seja(CodeContext *ctx, Stmt *stmt) {
    Symbol sym = stmt->as.seja.sym;
    if(st_get_categoria(&ctx->prog.syms, sym) == SYM_const)
        return; // não há necessidade de emitir essa instrução

    Tipo t = st_get_tipo(&ctx->prog.syms, sym);
    StringView name = st_get_name(&ctx->prog.syms, sym);
    code_tipo(ctx, t, name);

    if(stmt->as.seja.expr != NULL) {
        code_emit(ctx, " = ");
        code_expr(ctx, stmt->as.seja.expr);
    }
    // Declarações auxiliares para vetores
    emit_size_decl(ctx, t, name, false);
}

static void code_stmt_estrutura(CodeContext *ctx, Stmt *stmt) {
    Tipo t = st_get_tipo(&ctx->prog.syms, stmt->as.estrutura);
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
    for(int i = 0; i < params->count; ++i) {
        if(!first) code_emit(ctx, ",\n");
        else first = false;
        Tipo t          = params_get_tipo(params, i);
        StringView name = params_get_name(params, i);
        bool ref        = params_is_ref(params, i);

        code_emit(ctx, CODE_indent);
        if(ref) code_tipo_ptr(ctx, t, name);
        else code_tipo(ctx, t, name);
        // Parâmetros auxiliares para vetores
        emit_size_decl(ctx, t, name, true);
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
    for(int i = 0; i < casos->count; ++i)
        code_stmt(ctx, casos->contents[i]);
    code_emit(ctx, "}");
}

static void code_stmt_caso(CodeContext *ctx, Stmt *stmt) {
    Expr *cond = stmt->as.caso.condition;
    if(cond != NULL) {
        code_emit(ctx, "case ");
        code_expr(ctx, cond);
        code_emit(ctx, ": ");
    } else code_emit(ctx, "default: ");
    code_stmt(ctx, stmt->as.caso.then_do);
    code_emit(ctx, "break");
}

// Estruturas de repetição -----------------------------------------------------

static void code_stmt_enquanto(CodeContext *ctx, Stmt *stmt) {
    ctx->loop_depth += 1;
    code_emit(ctx, "while");
    code_expr(ctx, stmt->as.enquanto.condition); // já inclui os parênteses
    code_stmt(ctx, stmt->as.enquanto.body);
    ctx->loop_depth -= 1;
}

static void code_stmt_para(CodeContext *ctx, Stmt *stmt) {
    ctx->loop_depth += 1;
    Symbol controle = stmt->as.para.controle;
    StringView name = st_get_name(&ctx->prog.syms, controle);
    code_emit(ctx, "for(int %s = ", SV_fmt(name));
    code_expr(ctx, stmt->as.para.init);
    code_emit(ctx, ";");

    code_expr(ctx, stmt->as.para.condition);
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

    Symbol controle = stmt->as.para_pascal.controle;
    StringView name = st_get_name(&ctx->prog.syms, controle);
    code_emit(ctx, "for(int %s = ", SV_fmt(name));
    code_expr(ctx, stmt->as.para_pascal.start);

    code_emit(ctx, "; %s < ", SV_fmt(name));
    code_expr(ctx, stmt->as.para_pascal.end);

    code_emit(ctx, "; %s += ", SV_fmt(name));
    code_expr(ctx, stmt->as.para_pascal.passo);
    code_stmt(ctx, stmt->as.para_pascal.body);
    ctx->loop_depth -= 1;
}

// Laço para-cada --------------------------------------------------------------

static void emit_size_depth(CodeContext *ctx, Tipo tipo, int depth) {
    int d = 0;
    Tipo t = tipo;
    bool done = false;
    while(!done) {
        switch(t.cat) {
            case CAT_vetor:
                if(d == depth) {
                    code_emit(ctx, "%d", t.as.vetor->tam);
                    done = true;
                }
                t = t.as.vetor->interno;
                break;
            case CAT_vs:
                if(d == depth) {
                    code_emit(ctx, "%d", t.as.vs.tam);
                    done = true;
                }
                break;
            default:
                done = true;
        }
        d += 1;
    }
}

static void emit_size_aux(CodeContext *ctx, Lval *lval) {
    if(lval->tipo == LVAL_symbol) {
        // Caso particular mais simples
        StringView name = st_get_name(&ctx->prog.syms, lval->as.sym);
        code_emit(ctx, CODE_prefix "%s_n0", SV_fmt(name));
        return;
    }
    // Consideramos os lvalues aninhados em ordem reversa
    PtrVec vec;
    Lval *ptr = lval;
    bool done = false;
    ptr_vec_init(&vec);
    while(!done) {
        ptr_vec_push(&vec, ptr);
        switch(ptr->tipo) {
            case LVAL_arr_position:
                ptr = ptr->as.arr_position.arr;
                break;
            case LVAL_field_access:
                ptr = ptr->as.field_access.estrutura;
                break;
            default:
                done = true;
        }
    }
    // Calculamos o nível de profundidade e o tipo no final
    Tipo t;
    Symbol sym;
    int depth = 0;
    bool estrut = false;
    Vec32 f;
    vec32_init(&f);
    while(vec.count > 0) {
        Lval *ptr = *(Lval**)ptr_vec_top(&vec);
        ptr_vec_pop(&vec);
        switch(ptr->tipo) {
            case LVAL_arr_position:
                depth += 1;
                break;
            case LVAL_field_access:
                estrut = true;
                depth = 0;
                vec32_push(&f, ptr->as.field_access.field);
                break;
            case LVAL_symbol:
                sym = ptr->as.sym;
                break;
            default: break;
        }
    }
    ptr_vec_free(&vec);
    StringView name = st_get_name(&ctx->prog.syms, sym);
    if(!estrut) {
        vec32_free(&f);
        code_emit(ctx, CODE_prefix "%s_n%d", SV_fmt(name), depth);
        return;
    }
    t = st_get_tipo(&ctx->prog.syms, sym);
    for(int i = 0; i < f.count; ++i) {
        t = tipo_interno_efetivo(t, NULL);
        t = fields_get_tipo(&t.as.estrut->fields, f.contents[i]);
    }
    vec32_free(&f);
    emit_size_depth(ctx, t, depth);
}

static void code_tipo_aux(CodeContext *ctx, Tipo t, StringView name) {
    if(tipo_vetor(t)) code_tipo_ptr(ctx, t, name);
    else code_tipo(ctx, t, name);
}

static void code_stmt_para_cada(CodeContext *ctx, Stmt *stmt) {
    ctx->loop_depth += 1;
    code_emit(ctx, "for(size_t " CODE_prefix "i%d = 0; "
            CODE_prefix "i%d < ", ctx->loop_depth, ctx->loop_depth);
    emit_size_aux(ctx, stmt->as.para_cada.collection);
    code_emit(ctx, "; ++" CODE_prefix "i%d) {\n", ctx->loop_depth);

    Symbol sym = stmt->as.para_cada.iter_sym;
    Tipo iter_t = st_get_tipo(&ctx->prog.syms, sym);
    StringView name = st_get_name(&ctx->prog.syms, sym);
    code_tipo_aux(ctx, iter_t, name);
    code_emit(ctx, " = (");
    code_tipo_s(ctx, iter_t);
    code_emit(ctx, ")");
    code_lval(ctx, stmt->as.para_cada.collection);
    code_emit(ctx, "[" CODE_prefix "i%d]", ctx->loop_depth);
    emit_size_decl(ctx, iter_t, name, false);
    code_emit(ctx, ";\n"); // para finalizar as declarações

    code_stmt(ctx, stmt->as.para_cada.body);
    code_emit(ctx, "}\n");
    ctx->loop_depth -= 1;
}

// Outras instruções -----------------------------------------------------------

static void code_stmt_block(CodeContext *ctx, Stmt *stmt) {
    PtrVec *vec = stmt->as.block.stmts;
    if(stmt->as.block.scope) code_emit(ctx, "{\n");
    for(int i = 0; i < vec->count; ++i) {
        code_stmt(ctx, vec->contents[i]);
    }
    if(stmt->as.block.scope) code_emit(ctx, "}\n");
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
        case STMT_se:
        case STMT_escolha:
        case STMT_para:
        case STMT_para_pascal:
        case STMT_para_cada:
            break;
        default:
            code_emit(ctx, ";\n");
    }
    if(stmt->tipo != STMT_block && stmt->tipo != STMT_func_decl) {
    }
}
