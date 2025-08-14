#include <stdbool.h>
#include <assert.h>

#include "code.h"
#include "tipos.h"
#include "string/view.h"

// Representações em C dos tipos primitivos
static const char *tipo_lower [NUM_TIPOS] = {
    [ TIPO_inteiro  ] = "int32_t"        ,
    [ TIPO_real     ] = "double"         ,
    [ TIPO_logico   ] = "bool"           ,
    [ TIPO_vazio    ] = "void"           ,
    [ TIPO_texto    ] = CODE_pre "texto" ,
    [ TIPO_carac    ] = CODE_pre "carac" ,
    [ TIPO_invalido ] = NULL             ,
};

void code_tipo_cast(CodeContext *ctx, Tipo tipo) {
    int d;
    Tipo interno;
    switch(tipo.cat) {
        case CAT_simples:
            code_emit(ctx, "(%s)", tipo_lower[tipo.as.simples]);
            break;
        case CAT_vs:
            assert(tipo.as.vs.tam < 0 && "[?] Cast para vetor não dinâmico");
            code_emit(ctx, "(%s*)", tipo_lower[tipo.as.vs.interno]);
            break;
        case CAT_vetor:
            assert(tipo_vetor_dinamico(tipo)
                    && "[?] Cast para vetor não dinâmico");
            interno = tipo_interno_efetivo(tipo, &d);
            if(interno.cat == CAT_simples)
                code_emit(ctx, "(%s", tipo_lower[interno.as.simples]);
            else if(interno.cat == CAT_estrut)
                code_emit(ctx, "(%s", SV_fmt(interno.as.estrut->name));

            for(int i = 0; i < d; ++i)
                code_emit(ctx, "*");
            code_emit(ctx, ")");
            break;
        case CAT_estrut:
            assert(false && "[?] Cast para estrutura");
            break;
    }
}

// Retorna o nome do tipo interno efetivo do tipo
static const char *get_interno_name(Tipo t) {
    switch(t.cat) {
        case CAT_simples:
            return tipo_lower[t.as.simples];
        case CAT_estrut:
            return tipo_estrutura_name(t).text;
        case CAT_vs:
            return tipo_lower[t.as.vs.interno];
        case CAT_vetor:
            return get_interno_name(tipo_interno_efetivo(t, NULL));
    }
    __builtin_unreachable();
}

// Emite um par de nome e tipo para um tipo vetorial
static void code_tipo_vetor(CodeContext *ctx, Tipo tipo, StringView name) {
    bool dyn = tipo_vetor_dinamico(tipo), done = false;
    if(!dyn)
        code_emit(ctx, "%s[%d]", SV_fmt(name), tipo.as.vetor->tam);
    else code_emit(ctx, "*");
    Tipo t = tipo.as.vetor->interno;
    while(!done) {
        switch(t.cat) {
            case CAT_vetor:
                if(dyn) code_emit(ctx, "*");
                else code_emit(ctx, "[%d]", t.as.vetor->tam);
                t = t.as.vetor->interno;
                break;
            case CAT_vs:
                if(dyn) code_emit(ctx, "*");
                else code_emit(ctx, "[%d]", t.as.vs.tam);
                // fallthrough
            case CAT_simples:
            case CAT_estrut:
                done = true;
                break;
        }
    }
    if(dyn) code_emit(ctx, "%s", SV_fmt(name));
}

void code_tipo(CodeContext *ctx, Tipo tipo, StringView name) {
    const char *t = get_interno_name(tipo);
    code_emit(ctx, "%s ", t);
    switch(tipo.cat) {
        case CAT_simples:
        case CAT_estrut:
            code_emit(ctx, "%s", SV_fmt(name));
            break;
        case CAT_vs:
            if(tipo.as.vs.tam < 0) code_emit(ctx, "*%s", SV_fmt(name));
            else code_emit(ctx, "%s[%d]", SV_fmt(name), tipo.as.vs.tam);
            break;
        case CAT_vetor:
            code_tipo_vetor(ctx, tipo, name);
            break;
    }
}

void code_tipo_ptr(CodeContext *ctx, Tipo tipo, StringView name) {
    assert(!tipo_vetor(tipo) && "[?] code_tipo_ptr chamada em um vetor");
    const char *t = get_interno_name(tipo);
    code_emit(ctx, "%s *%s", t, SV_fmt(name));
}
