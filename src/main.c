#include <stdio.h>

#include "sym.h"
#include "ast.h"
#include "code.h"
#include "diag.h"
#include "parser.h"

#include "diag/print.h"
#include "string/repo.h"
#include "def/prog_desc.h"

#include "utils/files.h"
#include "utils/memory.h"

static void section(const char *title) {
    printf("%s\n---------------------------------------\n", title);
}

int main(int argc, char *argv[]) {
    const char *filename = "entrada.rasc";
    if(argc > 1) filename = argv[1];
    char *source = read_file(filename);

    ParseState parse;
    StringRepo strings;
    DiagVec diags;
    diag_vec_init(&diags);
    string_repo_init(&strings);
    parse_init(&parse, &strings, &diags, source);

    ProgramDesc prog = parse_prog(&parse);
    parse_free(&parse);

    section("Árvore sintática abstrata");
    ast_print(&prog.ast);
    section("\nTabela de símbolos");
    st_print(&prog.syms);

    if(diags.count > 0) {
        section("\nDiagnósticos");
        diag_vec_print(&diags, filename, source);
    }

    if(diags.count > 0) {
        // TODO fazer com que apenas erros impeçam a geração de código
        diag_vec_free(&diags);
        string_repo_free(&strings);
        program_desc_free(&prog);
        free_mem(source);
        return 1;
    }
    diag_vec_free(&diags);

    // Geração de código C
    /*
    CodeContext code;
    FILE *out = fopen("out.c", "w");
    if(out == NULL) out = stdout;
    code_ctx_init(&code, prog, out);
    code_gen(&code);
    fclose(out);
    */

    string_repo_free(&strings);
    program_desc_free(&prog);
    free_mem(source);
    return 0;
}
