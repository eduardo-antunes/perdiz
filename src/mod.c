#include "mod.h"
#include "tipos.h"
#include "sym/core.h"
#include "ast/core.h"

void mod_init(Mod *mod, TipoArena tipos, SymTable symbols, Ast ast) {
    mod->tipos = tipos;
    mod->symbols = symbols;
    mod->ast = ast;
}

Stmt *mod_root(const Mod *mod) {
    return mod->ast.program;
}

void mod_free(Mod *mod) {
    ast_free(&mod->ast);
    st_free(&mod->symbols);
    tipo_arena_free(&mod->tipos);
}
