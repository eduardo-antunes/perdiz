#include <stdio.h>
#include <stdarg.h>

#include "mod.h"
#include "codegen_c.h"

static const char *codegen_c_prologue =
    "#include <stdio.h>\n"
    "#include <math.h>\n"
    "#include <stdbool.h>\n"
    "#include <stddef.h>\n"
    "#include <inttypes.h>\n"
    "int main() {\n";

static const char *codegen_c_epilogue =
    "return 0;\n"
    "}\n";

void codegen_emit(CodegenState *c, const char *format, ...) {
    va_list args;
    va_start(args, format);
    vfprintf(c->out, format, args);
    va_end(args);
}

void codegen_c(Mod in, FILE *out) {
    CodegenState code = { .in = in, .out = out };
    codegen_emit(&code, codegen_c_prologue);
    codegen_c_stmt(&code, mod_root(&in));
    codegen_emit(&code, codegen_c_epilogue);
}
