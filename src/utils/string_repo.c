#include <stddef.h>
#include <stdint.h>

#include "utils/hash.h"
#include "utils/memory.h"
#include "utils/strings.h"
#include "utils/string_repo.h"

#define INITIAL_CAP   64
#define GROWTH_FACTOR 2

// Aloca um vetor de baldes com baldes vazios
static StringView **get_buckets(size_t capacity) {
    StringView **buckets = reallocate(NULL, capacity, sizeof(StringView *));
    for(size_t i = 0; i < capacity; ++i) {
        buckets[i] = NULL;
    }
    return buckets;
}

// Aloca a capacidade inicial do repositório
static void alloc(StringRepo *repo) {
    repo->buckets = get_buckets(INITIAL_CAP);
    repo->capacity = INITIAL_CAP;
}

// Encontra o índice apropriado para a inserção da string dada. Caso ela já
// exista no vetor de baldes, retorna o índice de onde ela está
static size_t find_index(StringView **buckets, size_t capacity,
        StringView sv, uint64_t hash) {
    // A linha abaixo só funciona porque a capacidade é uma potência de 2
    size_t index = (size_t)(hash & (uint64_t)(capacity - 1));

    // Endereçamento aberto com prova linear
    while(buckets[index] != NULL) {
        // Testamos a igualdade das chaves
        if(string_view_equal(sv, *buckets[index])) {
            // Achamos nosso homem
            return index;
        }
        // Tentamos o próximo balde
        index += 1;
        if(index >= capacity) index = 0;
    }
    return index; // balde vazio onde ela pode ser inserida
}

// Aumenta a capacidade de memória do repositório
static void expand(StringRepo *repo) {
    int cap = repo->capacity * GROWTH_FACTOR;
    StringView **new_buckets = get_buckets(cap);

    // Infelizmente, é preciso reinserir cada uma das antigas strings no novo
    // vetor de baldes. Felizmente, não é um processo muito complicado
    for(size_t i = 0; i < repo->capacity; ++i) {
        if(repo->buckets[i] == NULL) continue; // balde vazio

        // Encontramos um novo índice para o balde antigo
        uint64_t hash = hash_string_view(*repo->buckets[i]);
        size_t index = find_index(new_buckets, cap, *repo->buckets[i], hash);

        // E então simplesmente inserimos ele lá
        new_buckets[index] = repo->buckets[i];
    }

    // Trocamos o antigo vetor de baldes pelo novo
    free_mem(repo->buckets); // desalocamos o vetor em si
    repo->buckets = new_buckets;
    repo->capacity = cap;
}

// Insere uma chave no repositório
static const StringView *insert(StringRepo *repo, StringView *sv_ptr,
        size_t index, uint64_t hash) {
    // Antes de mais nada, checamos se mais memória é necessária. A ideia aqui
    // é limitar o fator de carga a 0.5
    if(repo->count + 1 >= repo->capacity / 2) {
        expand(repo);
        // Precisamos recalcular o índice após uma expansão
        index = find_index(repo->buckets, repo->capacity, *sv_ptr, hash);
    }
    // Simplesmente colocamos o treco na memória
    repo->count += 1;
    repo->buckets[index] = sv_ptr;
    return sv_ptr;
}

#undef INITIAL_CAP
#undef GROWTH_FACTOR

// Interface pública -----------------------------------------------------------

void string_repo_init(StringRepo *repo) {
    repo->buckets = NULL;
    repo->count = repo->capacity = 0;
}

void string_repo_free(StringRepo *repo) {
    // O repositório tem propriedade de memória de todas as strings, que devem
    // portanto ser desalocadas aqui. NOTA talvez um alocador de arena seja
    // uma boa?
    for(size_t i = 0; i < repo->capacity; ++i) {
        if(repo->buckets[i] == NULL) continue;
        free_mem((void*) repo->buckets[i]->text);
        free_mem(repo->buckets[i]);
    }
    free_mem(repo->buckets); // libera o vetor em si
    string_repo_init(repo);
}

const StringView *string_repo_get(StringRepo *repo, const char *text) {
    return string_repo_get_view(repo, string_view_init(text));
}

const StringView *string_repo_get_view(StringRepo *repo, StringView sv) {
    if(repo->buckets == NULL) alloc(repo); // aloca memória necessária

    // Se a chave já existe no repositório, acabamos
    uint64_t hash = hash_string_view(sv);
    size_t index = find_index(repo->buckets, repo->capacity, sv, hash);
    if(repo->buckets[index] != NULL)
        return repo->buckets[index];

    // Senão, precisamos adicioná-la ao repositório. É necessário fazer uma
    // cópia que seja de propriedade nossa, antes de mais nada
    StringView *copy = get_new(StringView);
    *copy = string_view_copy(sv);
    return insert(repo, copy, index, hash);
}

const StringView *string_repo_get_owned(StringRepo *repo, String str) {
    if(repo->buckets == NULL) alloc(repo); // aloca memória necessária

    // Se a chave já existe no repositório, acabamos
    StringView sv = string_view_from(str);
    uint64_t hash = hash_string_view(sv);
    size_t index = find_index(repo->buckets, repo->capacity, sv, hash);
    if(repo->buckets[index] != NULL)
        return repo->buckets[index];

    // Não há necessidade de copiar profundamente a string aqui. Simplesmente
    // copiamos ponteiros, assumindo propriedade de uma alocação anterior
    StringView *copy = get_new(StringView);
    *copy = sv;
    return insert(repo, copy, index, hash);
}
