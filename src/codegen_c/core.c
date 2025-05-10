#include <stdio.h>
#include <stdarg.h>

#include "mod.h"
#include "iter.h"
#include "tipos.h"
#include "codegen_c.h"

static const char *includes[] = {
    "stdio", "math", "stdbool", "stddef", "inttypes", NULL
};

void codegen_emit(CodegenState *c, const char *format, ...) {
    va_list args;
    va_start(args, format);
    vfprintf(c->out, format, args);
    va_end(args);
}

// Declara um tipo vetorial como uma estrutura de C
static void codegen_c_declara_vetor(CodegenState *c, TipoVetor *v) {
    codegen_emit(c, "struct vetor_");
    tipo_print(c->out, v->interno);
}

void codegen_c(Mod in, FILE *out) {
    CodegenState code = { .in = in, .out = out };
    // Antes de mais nada, precisamos emitir os includes apropriados
    for(int i = 0; includes[i] != NULL; ++i)
        codegen_emit(&code, "#include <%s.h>\n", includes[i]);
    codegen_emit(&code, "\n");

    // Semanticamente, os vetores da linguagem "conhecem" o próprio tamanho,
    // mesmo em tempo de execução. Isso implica em uma representação de
    // estrutura, que evidentemente deve ser declarada antes de ser utilizada.
    // Assim sendo, a segunda coisa que deve existir no programa gerado é a
    // declaração de tais estruturas; assim sendo, as estruturas definidas pelo
    // usuário já podem também ser declaradas
    Iter iter_vetor = ITER_START;
    while(1) {
        TipoVetor *tipo_vetor = tipo_vetor_next(&in.tipos, &iter_vetor);
        if(ITER_END(iter_vetor)) break;

    }

    codegen_c_stmt(&code, mod_root(&in));
}
