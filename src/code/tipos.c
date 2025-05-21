#include "code.h"
#include "string/core.h"
#include "string/repo.h"
#include "string/view.h"
#include "tipos.h"

// Correspondência entre os tipos da linguagem e os da linguagem C
static const char *code_tipo_text [NUM_TIPOS] = {
    [ TIPO_inteiro  ] = "int32_t" ,
    [ TIPO_real     ] = "double"  ,
    [ TIPO_logico   ] = "bool"    ,
    [ TIPO_vazio    ] = "void"    ,
    [ TIPO_texto    ] = CODE_prefix "texto" ,
    [ TIPO_carac    ] = CODE_prefix "carac" ,
    [ TIPO_invalido ] = NULL,
};

// Escreve o tipo fornecido no scratchpad
static void code_scratch_tipo(CodeContext *ctx, Tipo tipo) {
    switch(tipo.cat) {
        case CAT_simples:
            string_write(&ctx->pad, "%s",
                    code_tipo_text[tipo.as.simples]);
            break;
        case CAT_vs:
            string_write(&ctx->pad, CODE_prefix "%s_ref",
                    tipo_simples_text[tipo.as.vs.interno]);
            break;
        case CAT_vetor:
            string_write(&ctx->pad, CODE_prefix);
            code_scratch_tipo(ctx, tipo_interno_efetivo(tipo));
            bool done = false;
            while(!done) {
                switch(tipo.cat) {
                    case CAT_vetor:
                        string_write(&ctx->pad, "_%d",
                                tipo.as.vetor->tam);
                        tipo = tipo.as.vetor->interno;
                        break;
                    case CAT_vs:
                        string_write(&ctx->pad, "_%d",
                                tipo.as.vs.tam);
                        // fallthrough
                    default:
                        done = true;
                }
            }
            break;
        case CAT_estrut:
            string_write(&ctx->pad, SV_FMT,
                    SV_ARG(tipo.as.estrut->name));
            break;
    }
}

void code_tipo(CodeContext *ctx, Tipo tipo) {
    code_scratch_clear(ctx);
    code_scratch_tipo(ctx, tipo);
    code_scratch_emit(ctx);
}

void code_type_env(CodeContext *ctx) {
    // Tipos nativos que não o são em C: caracteres e strings
    code_emit(ctx, "typedef int32_t %s;\n"
            "typedef struct { const char *text; size_t len; } %s;\n",
            code_tipo_text[TIPO_carac],
            code_tipo_text[TIPO_texto]);

    // Todos os vetores estáticos devem ser convertidos em estruturas,
    // conforme especificado no documento de semântica. Começamos pelos vetores
    // simples, que terão sempre de ser declarados
    for(TipoSimples t = TIPO_inteiro; t < TIPO_vazio; ++t) {
        code_scratch_tipo(ctx, tipo_simples_new(t));
        code_emit(ctx, "typedef struct { " SV_FMT " *a; size_t len; } "
                CODE_prefix "%s_ref;\n",
                SV_ARG(code_scratch_get(ctx)),
                tipo_simples_text[t]);
        code_scratch_clear(ctx);
    }

    // Então, partimos para os vetores não simples, que estão alocados em uma
    // arena própria para isso
    vetor_arena_iter it =
        vetor_arena_iter_begin(&ctx->prog.tipos.vetores);
    while(!vetor_arena_iter_end(&it)) {
        Vetor *v = vetor_arena_iter_next(&it);
        Tipo t = { .cat = CAT_vetor, .as.vetor = v };

        code_scratch_tipo(ctx, t);
        if(string_repo_has(&ctx->names, code_scratch_get(ctx)))
            continue; // esse tipo já foi emitido

        code_scratch_clear(ctx);
        code_scratch_tipo(ctx, v->interno);
        code_emit(ctx, "typedef struct { " SV_FMT " a[%d]; } ",
                SV_ARG(code_scratch_get(ctx)),
                v->tam);
        code_scratch_clear(ctx);

        code_scratch_tipo(ctx, t);
        code_emit(ctx, SV_FMT ";\n", SV_ARG(code_scratch_get(ctx)));

        // Antes de limpar o scratchpad, adicionamos o nome do tipo ao
        // repositório, para previnir sua repetição
        string_repo_get(&ctx->names, code_scratch_get(ctx));
        code_scratch_clear(ctx);
    }
}
