#include <stdio.h>
#include <stdlib.h>

#include "sym.h"
#include "ast.h"
#include "code.h"
#include "diag.h"
#include "parser.h"

#include "diag/print.h"
#include "string/repo.h"
#include "def/prog_desc.h"

#include "utils/memory.h"

static char *read_file(const char *path);

static void section(const char *title) {
    printf("%s\n---------------------------------------\n", title);
}

int main(int argc, char *argv[]) {
    DiagVec diags;
    StringRepo strings;
    diag_vec_init(&diags);
    string_repo_init(&strings);

    const char *prelude_filename = "lib/prelude.prd";
    char *prelude = read_file(prelude_filename);

    ParseState prelude_parse;
    parse_init(&prelude_parse, &strings, &diags, prelude);
    ProgramDesc prelude_prog = parse_prog(&prelude_parse);

    parse_free(&prelude_parse);
    free_mem(prelude);

    // -------------------------------------------------------------------------

    const char *filename = "entrada.prd";
    if(argc > 1) filename = argv[1];
    char *source = read_file(filename);

    ParseState parse;
    parse_init(&parse, &strings, &diags, source);
    parse_include(&parse, &prelude_prog.syms);
    program_desc_free(&prelude_prog);

    ProgramDesc prog = parse_prog(&parse);
    parse_free(&parse);

    section("Árvore sintática abstrata");
    ast_print(&prog.ast);
    section("\nTabela de símbolos");
    st_print(&prog.syms);
    st_check_functions(&prog.syms, &diags);

    bool has_error = false;
    if(diags.count > 0) {
        section("\nDiagnósticos");
        diag_vec_print(&diags, filename, source);
        has_error = diag_vec_has_error(&diags);
    }
    diag_vec_free(&diags);
    free_mem(source);

    // Geração de código C
    if(!has_error) {
        CodeContext code;
        FILE *out = fopen("out.c", "w");
        if(out == NULL) out = stdout;
        code_ctx_init(&code, prog, out);
        code_gen(&code);
        fclose(out);
    }

    string_repo_free(&strings);
    program_desc_free(&prog);
    return 0;
}

// -----------------------------------------------------------------------------

static char *read_file(const char *path) {
    FILE *arq = fopen(path, "rb");
    if(arq == NULL) {
        fprintf(stderr, "[!] Arquivo '%s' não pôde ser aberto\n", path);
        exit(74);
    }
    fseek(arq, 0, SEEK_END);
    size_t arq_size = ftell(arq);
    rewind(arq);

    char *buffer = get_mem((arq_size + 1) * sizeof(char));
    size_t n = fread(buffer, sizeof(char), arq_size, arq);
    if(n < arq_size) {
        fprintf(stderr, "[!] Arquivo '%s' não pôde ser totalmente lido\n", path);
        exit(75);
    }
    buffer[n] = '\0'; // terminando com 0 manualmente
    fclose(arq);
    return buffer;
}
