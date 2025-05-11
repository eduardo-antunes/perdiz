#include <stdio.h>
#include <stdarg.h>

#include "codegen_c.h"
#include "def/prog_desc.h"

static const char *includes[] = {
    "stdio", "math", "stdbool", "stddef", "inttypes", NULL
};

void codegen_emit(CodegenState *c, const char *format, ...) {
    va_list args;
    va_start(args, format);
    vfprintf(c->out, format, args);
    va_end(args);
}

void codegen_c(ProgramDesc in, FILE *out) {
    CodegenState code = { .in = in, .out = out };
    // Antes de mais nada, precisamos emitir os includes apropriados
    for(int i = 0; includes[i] != NULL; ++i)
        codegen_emit(&code, "#include <%s.h>\n", includes[i]);
    codegen_emit(&code, "\n");

    codegen_c_stmt(&code, program_desc_root(&in));
}
