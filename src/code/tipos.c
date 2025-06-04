#include <stdbool.h>

#include "code.h"
#include "tipos.h"
#include "tipos/fields.h"

#include "string/core.h"
#include "string/repo.h"
#include "string/view.h"
#include "utils/memory.h"

static const char *code_tipo_text [NUM_TIPOS] = {
    [ TIPO_inteiro  ] = "int32_t" ,
    [ TIPO_real     ] = "double"  ,
    [ TIPO_logico   ] = "bool"    ,
    [ TIPO_vazio    ] = "void"    ,
    [ TIPO_texto    ] = CODE_prefix "texto" ,
    [ TIPO_carac    ] = CODE_prefix "carac" ,
    [ TIPO_invalido ] = NULL,
};

// Escreve o nome de saída do tipo fornecido em um buffer temporário
// O parâmetro p diz se o nome está sendo emitido para servir como componente
// do nome de outro tipo, o que implica pequenas mudanças
static void codebuf_tipo_p(CodeContext *ctx, Tipo tipo, bool p) {
    switch(tipo.cat) {
        case CAT_simples:
            string_append(&ctx->buf, "%s", !p
                    ? code_tipo_text[tipo.as.simples]
                    : tipo_simples_text[tipo.as.simples]);
            break;
        case CAT_vs:
            if(!p) string_append(&ctx->buf, CODE_prefix);
            const char *texto = tipo_simples_text[tipo.as.vs.interno];
            string_append(&ctx->buf, "%s_ref", texto);
            break;
        case CAT_estrut:
            string_append(&ctx->buf, "%s",
                    SV_fmt(tipo.as.estrut->name));
            break;
        case CAT_vetor:
            if(!p) string_append(&ctx->buf, CODE_prefix);
            int depth;
            Tipo interno = tipo_interno_efetivo(tipo, &depth);
            codebuf_tipo_p(ctx, interno, true);
            for(int i = 0; i < depth - 1; ++i)
                string_append(&ctx->buf, "_ref");
            string_append(&ctx->buf, "_%d", tipo.as.vetor->tam);
            break;
    }
}

static void codebuf_tipo(CodeContext *ctx, Tipo tipo) {
    string_clear(&ctx->buf);
    codebuf_tipo_p(ctx, tipo, false);
}

// O mesmo que a função codebuf_tipo, mas emite um tipo "referência"
static void codebuf_tipo_ref(CodeContext *ctx, Tipo tipo) {
    string_clear(&ctx->buf);
    switch(tipo.cat) {
        case CAT_simples:
        case CAT_estrut:
            string_append(&ctx->buf, "*");
            codebuf_tipo_p(ctx, tipo, false);
            break;
        case CAT_vs:
            // Como dito na função codebuf_tipo_p, esse é um caso curioso
            codebuf_tipo_p(ctx, tipo, false);
            break;
        case CAT_vetor:
            string_append(&ctx->buf, CODE_prefix);
            int depth;
            Tipo interno = tipo_interno_efetivo(tipo, &depth);
            codebuf_tipo_p(ctx, interno, true);
            for(int i = 0; i < depth; ++i)
                string_append(&ctx->buf, "_ref");
            break;
    }
}

// -----------------------------------------------------------------------------

// Emite uma declaração de vetor simples para o tipo dado
void code_tipo_vs(CodeContext *ctx, TipoSimples t) {
    const char *real = code_tipo_text[t];
    codebuf_tipo_ref(ctx, tipo_vs_new(t, 0));
    // Declaração de uma struct de referência
    code_emit(ctx, "typedef struct {\n  %s *a;\n  size_t len;\n} %s;\n",
            real, codebuf_get(ctx));
    // Declaração de uma macro para conversão de vetor simples estático
    // para uma referência com ciência do tamanho
    code_emit(ctx, "#define " CODE_prefix "%s_toref(x) \\\n  "
            "(%s){ .a = (x), .len = sizeof(x)/sizeof((x)[0])}\n\n",
            tipo_simples_text[t], codebuf_get(ctx));
}

static bool codebuf_check(CodeContext *ctx, StringRepo *names) {
    return string_repo_has(names, string_get(&ctx->buf));
}

// Emite uma declaração de vetor não simples
// Checa se o tipo já não foi emitido antes de fazê-lo
void code_tipo_vetor(CodeContext *ctx, StringRepo *names, Vetor *vetor) {
    Tipo t = { .cat = CAT_vetor, .as.vetor = vetor };
    codebuf_tipo(ctx, t);
    if(codebuf_check(ctx, names))
        return; // já foi declarado

    Tipo interno = vetor->interno;
    switch(interno.cat) {
        case CAT_simples:
        case CAT_estrut:
            // Só precisamos do tipo em si mesmo
            codebuf_tipo(ctx, interno);
            break;
        case CAT_vetor:
            // Caso o tipo ainda não tenha sido declarado, precisamos que
            // isso aconteça aqui. Então, usamos o tipo referência dele
            code_tipo_vetor(ctx, names, interno.as.vetor);
            // fallthrough
        case CAT_vs:
            // Tanto nesse caso quanto no anterior, precisamos da ref.
            codebuf_tipo_ref(ctx, interno);
            break;
    }
    StringView interno_name = string_copy(&ctx->buf);
    codebuf_tipo(ctx, t);
    StringView tipo_name = string_copy(&ctx->buf);
    code_emit(ctx, "typedef struct { %s a[%d]; } %s;\n",
            SV_fmt(interno_name), vetor->tam, SV_fmt(tipo_name));

    // Declaração do tipo referência para o vetor (somente se já não tiver sido
    // declarado, o que pode acontecer)
    codebuf_tipo_ref(ctx, t); // nome adequado para a ref.
    if(!codebuf_check(ctx, names)) {
        code_emit(ctx, "typedef struct { %s *a; size_t len; } %s;\n",
                SV_fmt(interno_name), codebuf_get(ctx));
        // Salvamos o nome no repositório
        string_repo_get(names, string_get(&ctx->buf));
    }
    // Declaração da macro de conversão
    code_emit(ctx, "#define %s_toref(x) \\\n"
            "  (%s){ .a = (x).a, .len = %d }\n\n",
            SV_fmt(tipo_name), codebuf_get(ctx), vetor->tam);
    // Inserimos o nome do tipo no repositório, para indicar para
    // futuras invocações que ele já foi declarado
    string_repo_get(names, tipo_name);

    // Desalocações de memória temporária
    free_mem((void*) interno_name.text);
    free_mem((void*) tipo_name.text);
}

// Emite uma declaração correspondente à estrutura dada
void code_tipo_estrut(CodeContext *ctx, StringRepo *names,
        const Estrut *estrut) {
    // Se algum dos campos da estrutura for um vetor não simples, ele
    // precisará ser declarado antes da estrutura. Note que essa verificação
    // não é necessária para structs, pois o frontend já garante que elas
    // serão declaradas na ordem necessária
    const Fields *campos = &estrut->fields;
    for(Field f = 0; f < campos->count; ++f) {
        Tipo t = fields_get_tipo(campos, f);
        if(t.cat == CAT_vetor)
            code_tipo_vetor(ctx, names, t.as.vetor);
    }

    code_emit(ctx, "typedef struct {\n");
    for(Field f = 0; f < campos->count; ++f) {
        Tipo t = fields_get_tipo(campos, f);
        const char *name = fields_get_name(campos, f).text;
        codebuf_tipo(ctx, t);
        code_emit(ctx, "  %s %s;\n", codebuf_get(ctx), name);
    }
    code_emit(ctx, "} %s;\n\n", estrut->name.text);
}

// -----------------------------------------------------------------------------

void code_tipo(CodeContext *ctx, Tipo tipo) {
    codebuf_tipo(ctx, tipo);
    code_emit(ctx, "%s", codebuf_get(ctx));
}

void code_type_env(CodeContext *ctx) {
    StringRepo names;
    string_repo_init(&names);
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
        code_tipo_estrut(ctx, &names, estrut);
    }

    // 4. Tipos e macros para manipulação de vetores não simples.
    for(vetor_arena_iter it =
            vetor_arena_iter_begin(&ctx->prog.tipos.vetores);
            !vetor_arena_iter_end(&it);) {
        Vetor *vetor = vetor_arena_iter_next(&it);
        code_tipo_vetor(ctx, &names, vetor);
    }
    string_repo_free(&names);
}
