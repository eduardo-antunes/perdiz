#include <stdbool.h>

#include "code.h"
#include "tipos.h"
#include "tipos/fields.h"
#include "string/view.h"

static const char *tipo_lower [NUM_TIPOS] = {
    [ TIPO_inteiro  ] = "int32_t" ,
    [ TIPO_real     ] = "double"  ,
    [ TIPO_logico   ] = "bool"    ,
    [ TIPO_vazio    ] = "void"    ,
    [ TIPO_texto    ] = CODE_prefix "texto" ,
    [ TIPO_carac    ] = CODE_prefix "carac" ,
    [ TIPO_invalido ] = NULL,
};

void code_tipo_s(CodeContext *ctx, Tipo tipo) {
    switch(tipo.cat) {
        case CAT_simples:
            code_emit(ctx, "%s", tipo_lower[tipo.as.simples]);
            break;
        case CAT_estrut:
            code_emit(ctx, "%s", SV_fmt(tipo.as.estrut->name));
            break;
        default:
            __builtin_unreachable();
    }
}

void code_tipo(CodeContext *ctx, Tipo tipo, StringView name) {
    switch(tipo.cat) {
        case CAT_simples:
            code_emit(ctx, "%s %s",
                    tipo_lower[tipo.as.simples],
                    SV_fmt(name));
            break;
        case CAT_vs:
            code_emit(ctx, "%s %s[%d]",
                    tipo_lower[tipo.as.vs.interno],
                    SV_fmt(name),
                    tipo.as.vs.tam);
            break;
        case CAT_estrut:
            code_emit(ctx, "%s %s",
                    SV_fmt(tipo.as.estrut->name),
                    SV_fmt(name));
            break;
        case CAT_vetor:
            if(tipo.as.vetor->tam < 0) {
                // Vetores dinâmicos são representados como ponteiros
                code_tipo_ptr(ctx, tipo, name);
                break;
            }
            Tipo interno = tipo_interno_efetivo(tipo, NULL);
            code_tipo_s(ctx, interno);
            code_emit(ctx, " %s[%d]",
                    SV_fmt(name),
                    tipo.as.vetor->tam);
            tipo = tipo.as.vetor->interno;
            bool done = false;
            while(!done) {
                switch(tipo.cat) {
                    case CAT_vetor:
                        code_emit(ctx, "[%d]", tipo.as.vetor->tam);
                        tipo = tipo.as.vetor->interno;
                        break;
                    case CAT_vs:
                        code_emit(ctx, "[%d]", tipo.as.vs.tam);
                        // fallthrough
                    default:
                        done = true;
                }
            }
            break;
    }
}

void code_tipo_ptr(CodeContext *ctx, Tipo tipo, StringView name) {
    int d; Tipo interno;
    switch(tipo.cat) {
        case CAT_simples:
        case CAT_estrut:
            code_tipo_s(ctx, tipo);
            code_emit(ctx, " *%s", SV_fmt(name));
            break;
        case CAT_vs:
            code_tipo_s(ctx, tipo_simples_new(tipo.as.vs.interno));
            code_emit(ctx, " *%s", SV_fmt(name));
            break;
        case CAT_vetor:
            interno = tipo_interno_efetivo(tipo, &d);
            code_tipo_s(ctx, interno);
            code_emit(ctx, " ");
            for(int i = 0; i < d; ++i) code_emit(ctx, "*");
            code_emit(ctx, "%s", SV_fmt(name));
            break;
    }
}

void code_tipo_estrut_decl(CodeContext *ctx, Tipo tipo) {
    if(tipo.cat != CAT_estrut) return;
    Fields *fs = &tipo.as.estrut->fields;
    StringView name = tipo.as.estrut->name;

    code_emit(ctx, "typedef struct {\n");
    for(Field f = 0; f < fs->count; ++f) {
        Tipo tipo = fields_get_tipo(fs, f);
        StringView name = fields_get_name(fs, f);
        code_emit(ctx, "    ");
        code_tipo(ctx, tipo, name);
        code_emit(ctx, ";\n");
    }
    code_emit(ctx, "} %s", SV_fmt(name));
}
