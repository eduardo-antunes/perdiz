#pragma once

#include "symbols/core.h"
#include "strings/core.h"

typedef struct {
    const StringView *name; // internalizado
    SymbolId sym;
} Binding;

// Escopo individual. Consiste em um hashmap simples de amarrações. Os ponteiros
// para os nomes internalizados são usados como se fossem os hashes, o que é
// inortodoxo, mas poupa trabalho. Isso funciona porque, como consequência da
// internalização, os ponteiros são estáveis e únicos
typedef struct scope {
    Binding *bindings;
    size_t count, capacity;
} Scope;

void scope_init(Scope *s);

void scope_free(Scope *s);

// Retorna o símbolo correspondente ao nome dado ou NO_SYMBOL, caso a devida
// amarração não exista nesse escopo
SymbolId scope_get(const Scope *s, const StringView *name);

// Insere uma amarração em um escopo
void scope_insert(Scope *s, const StringView *name, SymbolId sym);
