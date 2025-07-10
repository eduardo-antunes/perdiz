#ifndef __perdiz_PRELUDE_H
#define __perdiz_PRELUDE_H

#include <string.h>
#include <stddef.h>
#include <stdbool.h>
#include <inttypes.h>

// Estado global de todo programa ----------------------------------------------
// Utilizando essencialmente para controle de alocações dinâmicas e recursos

extern struct string_arena __perdiz_string_arena;

// Inicialização/desalocação do estado global
void __perdiz_prelude_init();
void __perdiz_prelude_free();

// Utilitários de uso interno --------------------------------------------------

// Reporta um erro em tempo de execução
void __perdiz_erro(const char *msg);

// Aloca memória dinamicamente
void *__perdiz_realloc(void *ptr, size_t n, size_t size);

// Valores textuais ------------------------------------------------------------

typedef int32_t __perdiz_carac;
typedef struct {
    char *text;
    size_t len;
} __perdiz_texto;

#define __perdiz_make_texto(texto) \
    (__perdiz_texto){ .text = texto, .len = strlen(texto) }

// Calcula o tamanho em bytes do codepoint que começa no i-ésimo byte
size_t __perdiz_len_utf8(__perdiz_texto texto, size_t i);

// Retorna o codepoint que começa no i-ésimo byte
__perdiz_carac __perdiz_getch32(__perdiz_texto texto, size_t i);

// Codifica um codepoint em um buffer como UTF-8
void __perdiz_encode_utf8(__perdiz_carac ch, char enc[5]);

// Arena de strings dinamicamente alocadas
struct string_arena {
    struct string_region *first, *last;
    size_t capacity;
};

void __perdiz_string_arena_init(struct string_arena *ar);
void __perdiz_string_arena_free(struct string_arena *ar);

// Copia um buffer terminado com 0 para a arena
__perdiz_texto __perdiz_string_arena_copy(struct string_arena *ar,
        __perdiz_texto buf);

// Aloca um buffer de tamanho específico na arena (deixa espaço para o '\0')
__perdiz_texto __perdiz_string_arena_new(struct string_arena *ar,
        size_t size);

// Entrada e saída -------------------------------------------------------------

int32_t leia_inteiro();

double leia_real();

__perdiz_carac leia_caractere();

__perdiz_texto leia_linha();

#endif // __perdiz_PRELUDE_H
