#include "ast.h"
#include "sym.h"
#include "tipos.h"
#include "def/prog_desc.h"

void program_desc_init(ProgramDesc *prog, Ast ast,
        SymTable syms, TipoArena tipos) {
    prog->ast = ast;
    prog->syms = syms;
    prog->tipos = tipos;
}

void program_desc_free(ProgramDesc *prog) {
    ast_free(&prog->ast);
    st_free(&prog->syms);
    tipo_arena_free(&prog->tipos);
}

Stmt *program_desc_root(const ProgramDesc *prog) {
    return prog->ast.root;
}

void program_desc_discard_ast(ProgramDesc *prog) {
    ast_free(&prog->ast);
}
