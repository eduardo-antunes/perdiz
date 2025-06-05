#include "code.h"
#include "ast/expr.h"
#include "ast/lval.h"
#include "ast/args.h"
#include "string/view.h"

#include "sym.h"
#include "tipos.h"
#include "tipos/fields.h"
#include "utils/ptr_vec.h"

#define VEC_decl
#define VEC_impl
#define VEC_name   FieldVec
#define VEC_type   Field
#define VEC_(name) field_vec_##name
#include "data/vec.h"

// Emite argumentos auxiliares de tamanho para vetores
static void emit_size_args(CodeContext *ctx, Lval *lval) {
    if(lval->tipo == LVAL_symbol) {
        // Caso particular mais simples
        int depth;
        Tipo t = st_get_tipo(&ctx->prog.syms, lval->as.sym);
        StringView name = st_get_name(&ctx->prog.syms, lval->as.sym);
        tipo_interno_efetivo(t, &depth);
        for(int d = 0; d < depth; ++d)
            code_emit(ctx, ", " CODE_prefix "%s_n%d",
                    SV_fmt(name), d);
        return;
    }

    // A lógica aqui é mais ou menos a seguinte. Por padrão, para um argumento
    // vetorial, emitem-se todos os argumentos de tamanho para cada uma das
    // dimensões. No entanto, se um acesso a feito, uma dimensão é tirada da
    // jogada, e seu argumento de tamanho deve ser emitido.
    // Para vetores soltos, acessam-se as variáveis emitidas por
    // emit_size_decl. Para vetores dentro de estruturas, os tamanhos são lidos
    // da própria estrutura do tipo. NOTA é necessário percorrer a cadeia de
    // lvalues em pós-ordem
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
    Tipo t;
    Symbol sym;
    int start_depth = 0;
    bool estrut = false;

    FieldVec f;
    field_vec_init(&f);
    while(vec.count > 0) {
        Lval *ptr = *(Lval**)ptr_vec_top(&vec);
        ptr_vec_pop(&vec);
        switch(ptr->tipo) {
            case LVAL_arr_position:
                start_depth += 1;
                break;
            case LVAL_field_access:
                estrut = true;
                start_depth = 0;
                field_vec_push(&f, ptr->as.field_access.field);
                break;
            case LVAL_symbol:
                sym = ptr->as.sym;
                break;
            default: break;
        }
    }
    ptr_vec_free(&vec);
    t = st_get_tipo(&ctx->prog.syms, sym);
    StringView name = st_get_name(&ctx->prog.syms, sym);
    // Se houve acesso a campos, o tipo t é o tipo do último campo a ser
    // acessado, que é o primeiro no vetor f. Precisamos iterá-lo em ordem
    // reversa realizando cada acesso a campo no tipo
    if(estrut) for(int i = f.count - 1; i >= 0; --i) {
        t = tipo_interno_efetivo(t, NULL);
        t = fields_get_tipo(&t.as.estrut->fields, f.contents[i]);
    }
    field_vec_free(&f);
    if(!tipo_vetor(t)) return;
    // Finalmente, podemos emitir os argumentos auxiliares de fato
    int depth;
    tipo_interno_efetivo(t, &depth);
    for(int d = start_depth; d < depth; ++d) {
        if(estrut) switch(t.cat) {
            // TODO a ordem deve ser reversa aqui
            case CAT_vs:
                code_emit(ctx, ", %d", t.as.vs.tam);
                break;
            case CAT_vetor:
                code_emit(ctx, ", %d", t.as.vetor->tam);
                t = t.as.vetor->interno;
                break;
            default:
                __builtin_unreachable();
        } else code_emit(ctx,
                ", " CODE_prefix "%s_n%d",
                SV_fmt(name), d);
    }
}

static void code_args(CodeContext *ctx, Args *args) {
    bool first = true;
    for(int i = 0; i < args->count; ++i) {
        if(!first) code_emit(ctx, ", ");
        else first = false;
        if(args->contents[i].ref) {
            code_lval(ctx, args->contents[i].as.ref);
            // Vetores podem precisar de argumentos extras auxiliares
            emit_size_args(ctx, args->contents[i].as.ref);
        } else code_expr(ctx, args->contents[i].as.val);
    }
}

void code_call(CodeContext *ctx, FunCall call) {
    StringView name = st_get_name(&ctx->prog.syms, call.sym);
    code_emit(ctx, "%s(", SV_fmt(name));
    code_args(ctx, call.args);
    code_emit(ctx, ")");
}
