#include <stdbool.h>

#include "code.h"
#include "tipos.h"
#include "string/core.h"
#include "string/repo.h"
#include "string/view.h"
#include "tipos/fields.h"

// Correspondência entre os tipos simples da linguagem e os da linguagem C
static const char *code_tipo_text [NUM_TIPOS] = {
    [ TIPO_inteiro  ] = "int32_t" ,
    [ TIPO_real     ] = "double"  ,
    [ TIPO_logico   ] = "bool"    ,
    [ TIPO_vazio    ] = "void"    ,
    [ TIPO_texto    ] = CODE_prefix "texto" ,
    [ TIPO_carac    ] = CODE_prefix "carac" ,
    [ TIPO_invalido ] = NULL,
};

// Escreve o tipo fornecido no scratchpad. O parâmetro part diz se o tipo está
// sendo emitido para servir como parte do nome de outro; isso implica em
// algumas mudanças essencialmente cosméticas
static void code_scratch_tipo_p(CodeContext *ctx, Tipo tipo, bool part) {
    switch(tipo.cat) {
        case CAT_simples:
            string_append(&ctx->pad, "%s", !part
                    ? code_tipo_text[tipo.as.simples]
                    : tipo_simples_text[tipo.as.simples]);
            break;
        case CAT_vs:
            if(!part) string_append(&ctx->pad, CODE_prefix);
            const char *texto = tipo_simples_text[tipo.as.vs.interno];
            string_append(&ctx->pad, "%s_ref", texto);
            break;
        case CAT_estrut:
            string_append(&ctx->pad, "%s",
                    SV_fmt(tipo.as.estrut->name));
            break;
        case CAT_vetor:
            if(!part) string_append(&ctx->pad, CODE_prefix);
            code_scratch_tipo_p(ctx, tipo_interno_efetivo(tipo), true);
            bool done = false;
            while(!done) {
                switch(tipo.cat) {
                    case CAT_vetor:
                        string_append(&ctx->pad, "_%d",
                                tipo.as.vetor->tam);
                        tipo = tipo.as.vetor->interno;
                        break;
                    case CAT_vs:
                        string_append(&ctx->pad, "_%d",
                                tipo.as.vs.tam);
                        // fallthrough
                    default:
                        done = true;
                }
            }
            break;
    }
}

// O mesmo que a função code_scratch_tipo_p, mas o tipo não é parte de nada
static void code_scratch_tipo(CodeContext *ctx, Tipo tipo) {
    code_scratch_clear(ctx);
    code_scratch_tipo_p(ctx, tipo, false);
}

// -----------------------------------------------------------------------------

// Emite uma declaração de vetor simples para o tipo dado
// NOTA assume que o tipo não foi emitido previamente
void code_tipo_vs(CodeContext *ctx, TipoSimples t) {
    const char *real = code_tipo_text[t];
    code_scratch_tipo(ctx, tipo_vs_new(t, 0 /* não importa aqui */));

    // Declaração de uma struct de referência
    code_emit(ctx, "typedef struct {\n  %s *a;\n  size_t len;\n} %s;\n",
            real, code_scratch_get(ctx));

    // Declaração de uma macro para conversão de vetor simples estático
    // para uma referência com ciência do tamanho
    code_emit(ctx, "#define " CODE_prefix "%s_vs_toref(x) \\\n  "
            "(%s){ .a = (x), .len = sizeof(x)/sizeof((x)[0])}\n\n",
            tipo_simples_text[t], code_scratch_get(ctx));
}

// Emite uma declaração de vetor não simples
// Checa se o tipo já não foi emitido antes de fazê-lo
void code_tipo_vetor(CodeContext *ctx, Vetor *vetor) {
    Tipo t = { .cat = CAT_vetor, .as.vetor = vetor };
    code_scratch_tipo(ctx, t);
    if(string_repo_has(&ctx->names, string_get(ctx->pad)))
        return; // já foi declarado

    // Declaração do tipo do vetor em si
    code_scratch_tipo(ctx, vetor->interno);
    code_emit(ctx, "typedef struct { %s a[%d]; } ",
            code_scratch_get(ctx), vetor->tam);
    code_scratch_tipo(ctx, t);
    code_emit(ctx, "%s;\n", code_scratch_get(ctx));

    // Declaração do tipo referência para o vetor
    code_scratch_tipo(ctx, vetor->interno);
    code_emit(ctx, "typedef struct { %s *a; size_t len; } ",
            code_scratch_get(ctx));
    code_scratch_tipo(ctx, t);
    code_emit(ctx, "%s_ref;\n", code_scratch_get(ctx));

    // Declaração da macro de conversão
    code_emit(ctx, "#define %s_toref(x) \\\n"
            "(%s){ .a = (x), .len = %d }\n\n",
            code_scratch_get(ctx), code_scratch_get(ctx), vetor->tam);

    // Inserimos o nome do tipo no repositório, para indicar para
    // futuras invocações que ele já foi declarado
    string_repo_get(&ctx->names, string_get(ctx->pad));
}

// Emite uma declaração correspondente à estrutura dada
void code_tipo_estrut(CodeContext *ctx, const Estrut *estrut) {
    // Se algum dos campos da estrutura for um vetor não simples, ele
    // precisará ser declarado antes da estrutura. Note que essa verificação
    // não é necessária para structs, pois o frontend já garante que elas
    // serão declaradas na ordem necessária
    const Fields *campos = &estrut->fields;
    for(Field f = 0; f < campos->count; ++f) {
        Tipo t = fields_get_tipo(campos, f);
        if(t.cat == CAT_vetor)
            code_tipo_vetor(ctx, t.as.vetor);
    }

    code_emit(ctx, "typedef struct {\n");
    for(Field f = 0; f < campos->count; ++f) {
        Tipo t = fields_get_tipo(campos, f);
        const char *name = fields_get_name(campos, f).text;
        code_scratch_tipo(ctx, t);
        code_emit(ctx, "  %s %s;\n", code_scratch_get(ctx), name);
    }
    code_emit(ctx, "} %s;\n\n", estrut->name.text);
}

// -----------------------------------------------------------------------------

void code_tipo(CodeContext *ctx, Tipo tipo) {
    code_scratch_tipo(ctx, tipo);
    code_scratch_emit(ctx);
}

void code_type_env(CodeContext *ctx) {
    // O ambiente de tipagem pode ser divido em 4 partes
    // 1. Tipos primitivos da LP que não o são em C
    code_emit(ctx, "typedef int32_t %s;\n"
            "typedef struct { const char *text; size_t len; } %s;\n\n",
            code_tipo_text[TIPO_carac],
            code_tipo_text[TIPO_texto]);

    // 2. Tipos e macros para manipulação de vetores simples;
    for(TipoSimples t = TIPO_inteiro; t < TIPO_vazio; ++t)
        code_tipo_vs(ctx, t);

    // 3. Estruturas declaradas pelo usuário
    for(estrut_arena_iter it =
            estrut_arena_iter_begin(&ctx->prog.tipos.estruturas);
            !estrut_arena_iter_end(&it);) {
        const Estrut *estrut = estrut_arena_iter_next(&it);
        code_tipo_estrut(ctx, estrut);
    }

    // 4. Tipos e macros para manipulação de vetores não simples.
    for(vetor_arena_iter it =
            vetor_arena_iter_begin(&ctx->prog.tipos.vetores);
            !vetor_arena_iter_end(&it);) {
        Vetor *vetor = vetor_arena_iter_next(&it);
        code_tipo_vetor(ctx, vetor);
    }
}
