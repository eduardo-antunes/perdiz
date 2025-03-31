#include <stddef.h>

#include "sym/core.h"
#include "sym/scope.h"

#include "memory.h"
#include "string/view.h"
#include "string/repo.h"

typedef struct bind {
    StringView name; // internalizado
    SymbolId sym;
} Binding;

#define INITIAL_CAP   32
#define GROWTH_FACTOR 2

// Aloca um vetor de bindings vazias
static Binding *get_bindings(size_t capacity) {
    Binding *b = get_new_array(capacity, Binding);
    for(size_t i = 0; i < capacity; ++i)
        b[i].name.text = NULL;
    return b;
}

// Aloca capacidade inicial do escopo
static void alloc(Scope *s) {
    s->bindings = get_bindings(INITIAL_CAP);
    s->capacity = INITIAL_CAP;
}

// Encontra o índice apropriado para a inserção da string view
static size_t find_index(Binding *bindings, size_t capacity,
        StringView name) {
    // A linha abaixo só funciona porque a capacidade é uma potência de 2. Como
    // descrito no cabeçalho, usamos o próprio ponteiro como "hash"
    size_t index = (size_t) name.text & (capacity - 1);
    // Endereçamento aberto com prova linear
    while(bindings[index].name.text != NULL) {
        // Testamos a igualdade (aproveitando a internalização)
        if(sv_interned_equals(name, bindings[index].name))
            return index;
        index += 1;
        if(index >= capacity) index = 0;
    }
    return index; // amarração vazia
}

// Aumenta a capacidade de memória do escopo
static void expand(Scope *s) {
    size_t cap = s->capacity * GROWTH_FACTOR;
    Binding *new_bindings = get_bindings(cap);

    // Reinserção de chaves com a nova capacidade
    for(size_t i = 0; i < s->capacity; ++i) {
        if(s->bindings[i].name.text == NULL) continue; // vazio
        // Novo índice para a antiga amarração
        size_t index = find_index(new_bindings, cap, s->bindings[i].name);
        new_bindings[index] = s->bindings[i];
    }
    free_mem(s->bindings);
    s->bindings = new_bindings;
    s->capacity = cap;
}

#undef INITIAL_CAP
#undef GROWTH_FACTOR

// -----------------------------------------------------------------------------

void scope_init(Scope *s) {
    s->bindings = NULL;
    s->count = s->capacity = 0;
}

void scope_free(Scope *s) {
    free_mem(s->bindings);
    scope_init(s);
}

SymbolId scope_get(Scope *s, StringView name) {
    if(s->capacity == 0) alloc(s);
    size_t index = find_index(s->bindings, s->capacity, name);
    if(s->bindings[index].name.text == NULL) return NO_SYMBOL;
    return s->bindings[index].sym;
}

void scope_insert(Scope *s, StringView name, SymbolId sym) {
    if(s->capacity == 0) alloc(s);
    // Se por acaso o nome já existir, sobrescrevemos o símbolo
    size_t index = find_index(s->bindings, s->capacity, name);
    if(sv_interned_equals(name, s->bindings[index].name)) {
        s->bindings[index].sym = sym;
        return;
    }
    // Amarração ainda não existe; checamos se há memória suficiente
    if(s->count + 1 >= s->capacity / 2) {
        expand(s);
        // Precisamos recalcular o índice nesse caso
        index = find_index(s->bindings, s->capacity, name);
    }
    s->count += 1;
    s->bindings[index] = (Binding) { .name = name, .sym = sym };
}
