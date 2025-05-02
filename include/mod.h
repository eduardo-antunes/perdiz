#pragma once

#include "tipos.h"
#include "sym/core.h"
#include "ast/core.h"

// Resultado da análise sintática; é uma representação completa do programa
// processado. O nome vem do conceito de módulo
typedef struct {
    TipoArena tipos;
    SymTable symbols;
    Ast ast;
} Mod;

void mod_init(Mod *mod, TipoArena tipos, SymTable symbols, Ast ast);

Stmt *mod_root(const Mod *mod);

void mod_free(Mod *mod);
