#include <stdbool.h>

#include "code.h"
#include "tipos.h"
#include "tipos/fields.h"

#include "string/core.h"
#include "string/repo.h"
#include "string/view.h"
#include "utils/memory.h" // IWYU pragma: keep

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
            // Esse é um caso curioso na geração de código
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
            string_append(&ctx->pad, "_%d", tipo.as.vetor->tam);

            bool done = false;
            tipo = tipo.as.vetor->interno;
            while(!done) {
                switch(tipo.cat) {
                    case CAT_vetor:
                        string_append(&ctx->pad, "_ref");
                        tipo = tipo.as.vetor->interno;
                        break;
                    case CAT_vs:
                        string_append(&ctx->pad, "_ref");
                        // fallthrough
                    default:
                        done = true;
                }
            }
            break;
    }
}

// O mesmo que a função code_scratch_tipo_p, mas o tipo não é parte de nada, e
// o scratchpad é adequadamente reiniciado antes da escrita
static void code_scratch_tipo(CodeContext *ctx, Tipo tipo) {
    code_scratch_clear(ctx);
    code_scratch_tipo_p(ctx, tipo, false);
}

// O mesmo que a função code_scratch_tipo, mas emite um tipo "referência"
static void code_scratch_tipo_ref(CodeContext *ctx, Tipo tipo) {
    code_scratch_clear(ctx);
    switch(tipo.cat) {
        case CAT_simples:
        case CAT_estrut:
            string_append(&ctx->pad, "*");
            code_scratch_tipo_p(ctx, tipo, false);
            break;
        case CAT_vs:
            // Como dito na função code_scratch_tipo_p, esse é um caso curioso
            code_scratch_tipo_p(ctx, tipo, false);
            break;
        case CAT_vetor:
            string_append(&ctx->pad, CODE_prefix);
            code_scratch_tipo_p(ctx, tipo_interno_efetivo(tipo), true);
            bool done = false;
            while(!done) {
                switch(tipo.cat) {
                    case CAT_vetor:
                        string_append(&ctx->pad, "_ref");
                        tipo = tipo.as.vetor->interno;
                        break;
                    case CAT_vs:
                        string_append(&ctx->pad, "_ref");
                        // fallthrough
                    default:
                        done = true;
                }
            }
            break;
    }
}

// -----------------------------------------------------------------------------

// Emite uma declaração de vetor simples para o tipo dado
// NOTA assume que o tipo não foi emitido previamente
void code_tipo_vs(CodeContext *ctx, TipoSimples t) {
    const char *real = code_tipo_text[t];
    code_scratch_tipo_ref(ctx, tipo_vs_new(t, 0 /* não importa aqui */));

    // Declaração de uma struct de referência
    code_emit(ctx, "typedef struct {\n  %s *a;\n  size_t len;\n} %s;\n",
            real, code_scratch_get(ctx));

    // Declaração de uma macro para conversão de vetor simples estático
    // para uma referência com ciência do tamanho
    code_emit(ctx, "#define " CODE_prefix "%s_toref(x) \\\n  "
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

    Tipo interno = vetor->interno;
    switch(interno.cat) {
        case CAT_simples:
        case CAT_estrut:
            // Só precisamos do tipo em si mesmo
            code_scratch_tipo(ctx, interno);
            break;
        case CAT_vetor:
            // Caso o tipo ainda não tenha sido declarado, precisamos que
            // isso aconteça aqui. Então, usamos o tipo referência dele
            code_tipo_vetor(ctx, interno.as.vetor);
            // fallthrough
        case CAT_vs:
            // Tanto nesse caso quanto no anterior, precisamos da ref.
            code_scratch_tipo_ref(ctx, interno);
            break;
    }
    StringView interno_name = string_copy(&ctx->pad);
    code_scratch_tipo(ctx, t);
    StringView tipo_name = string_copy(&ctx->pad);
    code_emit(ctx, "typedef struct { %s a[%d]; } %s;\n",
            SV_fmt(interno_name), vetor->tam, SV_fmt(tipo_name));

    // Declaração do tipo referência para o vetor (somente se já não tiver sido
    // declarado, o que pode acontecer)
    code_scratch_tipo_ref(ctx, t); // nome adequado para a ref.
    if(!string_repo_has(&ctx->names, string_get(ctx->pad))) {
        code_emit(ctx, "typedef struct { %s *a; size_t len; } %s;\n",
                SV_fmt(interno_name), code_scratch_get(ctx));
        // Salvamos o nome no repositório
        string_repo_get(&ctx->names, string_get(ctx->pad));
    }

    // Declaração da macro de conversão
    code_emit(ctx, "#define %s_toref(x) \\\n"
            "  (%s){ .a = (x).a, .len = %d }\n\n",
            SV_fmt(tipo_name), code_scratch_get(ctx), vetor->tam);

    // Inserimos o nome do tipo no repositório, para indicar para
    // futuras invocações que ele já foi declarado
    string_repo_get(&ctx->names, tipo_name);

    // Desalocações de memória temporária
    SV_free(interno_name);
    SV_free(tipo_name);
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

    // 3. Estruturas declaradas pelo usuário;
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
