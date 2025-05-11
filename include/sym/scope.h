#pragma once

#include "sym.h"
#include "string/view.h"

// Um escopo individual consiste em um hashmap simples de amarrações. Os ponteiros
// para os nomes internalizados são usados como se fossem os hashes, o que é
// inortodoxo, mas poupa trabalho. Isso funciona porque, como consequência da
// internalização, os ponteiros são estáveis e únicos

typedef struct {
    struct scope_bind *bindings;
    int count, capacity;
} Scope;

void scope_init(Scope *s);
void scope_free(Scope *s);

// Retorna o símbolo correspondente ao nome dado ou NO_SYMBOL, caso a devida
// amarração não exista nesse escopo
Symbol scope_get(Scope *s, StringView name);

// Insere uma amarração em um escopo
void scope_insert(Scope *s, StringView name, Symbol sym);
