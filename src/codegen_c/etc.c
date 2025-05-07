#include "tipos.h"
#include "ast/expr.h"
#include "codegen_c.h"

static const char *tipo_codegen_text[] = {
    [ TIPO_inteiro ] = "int64_t"      ,
    [ TIPO_real    ] = "double"       ,
    [ TIPO_logico  ] = "bool"         ,
    [ TIPO_texto   ] = "const char *" , // NOTA isso vai ficar mais complexo
    [ TIPO_carac   ] = "unsigned"     , // NOTA isso vai ficar mais complexo
    [ TIPO_vazio   ] = "void"         ,
};

static void codegen_c_args(CodegenState *c, Args *args) {
    for(size_t i = 0; i < args->count; ++i) {
        if(args->contents[i].ref)
            codegen_c_lval(c, args->contents[i].as.ref);
        else codegen_c_expr(c, args->contents[i].as.val);
        codegen_emit(c, ",");
    }
}

void codegen_c_call(CodegenState *c, FunCall call) {
    StringView name = st_get_name(&c->in.symbols, call.sym);
    codegen_emit(c, SV_FMT "(", SV_ARG(name));
    codegen_c_args(c, call.args);
    codegen_emit(c, ")");
}

void codegen_c_tipo(CodegenState *c, Tipo tipo) {
    switch(tipo.cat) {
        case CAT_simples:
            codegen_emit(c, "%s", tipo_codegen_text[tipo.as.simples]);
            break;
        case CAT_vetor:
            codegen_c_tipo(c, tipo.as.vetor->interno);
            codegen_emit(c, "*");
            break;
        case CAT_vs:
            codegen_emit(c, "%s", tipo_codegen_text[tipo.as.vs.interno]);
            codegen_emit(c, "*");
            break;
        case CAT_estrut:
            codegen_emit(c, SV_FMT, SV_ARG(tipo.as.estrutura->name));
            break;
    }
}
