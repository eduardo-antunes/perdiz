#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "memory.h"
#include "string/hash.h"
#include "string/view.h"
#include "string/repo.h"
#include "string/arena.h"

typedef struct hashed_view {
    const char *text;
    size_t length;
    uint64_t hash;
} HashedView;

static HashedView hashed_from_view(StringView sv, uint64_t hash) {
    return (HashedView){.text = sv.text,.length = sv.length,.hash = hash};
}

static StringView view_from_hashed(HashedView sb) {
    return sv_init(sb.text, sb.length);
}

static bool hashed_equals(HashedView sb1, HashedView sb2) {
    if(sb1.length != sb2.length) return false;
    return memcmp(sb1.text, sb2.text, sb1.length) == 0;
}

// -----------------------------------------------------------------------------

static HashedView *hashed_arr_new(size_t cap) {
    HashedView *arr = get_new_array(cap, HashedView);
    memset(arr, 0, cap * sizeof(HashedView));
    return arr;
}

static void hashed_arr_free(HashedView *arr) {
    free_mem(arr);
}

// Encontra o índice apropriado para a inserção da string dada
// Esse será o lugar onde ela já está caso ela já esteja internalizada
static size_t hashed_arr_find(HashedView *arr, size_t cap, HashedView hv) {
    // O hashset opera por endereçamento aberto com prova linear; o esquema
    // mais simples para a construção de uma estrutura desse tipo
    size_t ind = (size_t)(hv.hash & (uint64_t)(cap - 1));
    while(arr[ind].text != NULL) {
        if(hashed_equals(hv, arr[ind])) return ind;
        ind += 1; if(ind >= cap) ind = 0;
    }
    return ind;
}

// -----------------------------------------------------------------------------

#define INITIAL_CAP   64
#define GROWTH_FACTOR 2

// Aloca a memória inicial do repositório
static void string_repo_alloc(StringRepo *sr) {
    sr->contents = hashed_arr_new(INITIAL_CAP);
    sr->capacity = INITIAL_CAP;
}

// Aumenta a capacidade de memória do repositório
static void string_repo_resize(StringRepo *sr) {
    size_t cap = sr->capacity * GROWTH_FACTOR;
    HashedView *arr = hashed_arr_new(cap);

    // Precisamos reinserir cada uma das velhas chaves no novo vetor
    for(size_t i = 0; i < sr->capacity; ++i) {
        if(sr->contents[i].text == NULL) continue;
        size_t new_ind = hashed_arr_find(arr, cap, sr->contents[i]);
        arr[new_ind] = sr->contents[i];
    }
    hashed_arr_free(sr->contents);
    sr->contents = arr;
    sr->capacity = cap;
}

// Insere uma nova string no repositório
static void string_repo_insert(StringRepo *sr, HashedView hv, size_t index) {
    // Antes de mais nada, checamos se mais memória é necessária. A ideia aqui
    // é limitar o fator de carga a 0.5, para manter um bom desempenho
    if(sr->count + 1 >= sr->capacity / 2) {
        string_repo_resize(sr);
        index = hashed_arr_find(sr->contents, sr->capacity, hv);
    }
    sr->count += 1;
    sr->contents[index] = hv;
}

#undef INITIAL_CAP
#undef GROWTH_FACTOR

// -----------------------------------------------------------------------------

void string_repo_init(StringRepo *sr) {
    string_arena_init(&sr->arena);
    sr->contents = NULL;
    sr->count = sr->capacity = 0;
}

void string_repo_free(StringRepo *sr) {
    string_arena_free(&sr->arena);
    hashed_arr_free(sr->contents);
    string_repo_init(sr);
}

StringView string_repo_get(StringRepo *sr, StringView sv) {
    if(sr->contents == NULL) string_repo_alloc(sr);
    // Se a chave já existe no repositório, acabamos
    uint64_t hash_code = hash_sv(sv);
    HashedView hv = hashed_from_view(sv, hash_code);
    size_t ind = hashed_arr_find(sr->contents, sr->capacity, hv);
    if(sr->contents[ind].text != NULL)
        return view_from_hashed(sr->contents[ind]);

    // Do contrário, precisamos copiar os seus conteúdos para a arena e inserir
    // a chave no lugar apropriado. Retornamos uma ref. para a nova alocação
    sv = string_arena_alloc(&sr->arena, sv);
    hv = hashed_from_view(sv, hash_code);
    string_repo_insert(sr, hv, ind);
    return sv;
}
