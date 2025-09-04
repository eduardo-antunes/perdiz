#ifndef __perdiz_PRELUDE_H
#define __perdiz_PRELUDE_H

#include <string.h> // IWYU pragma: keep
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <inttypes.h>

typedef int32_t __perdiz_size;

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
void *__perdiz_realloc(void *ptr, __perdiz_size n, __perdiz_size size);

// Valores textuais ------------------------------------------------------------

typedef int32_t __perdiz_carac;
typedef struct {
    char *text;
    __perdiz_size len;
} __perdiz_texto;

#define __perdiz_make_texto(texto) \
    (__perdiz_texto){ .text = texto, .len = strlen(texto) }

// Calcula o tamanho em bytes do codepoint que começa no i-ésimo byte
__perdiz_size __perdiz_len_utf8(__perdiz_texto texto, __perdiz_size i);

// Encontra a posição do codepoint anterior à posição dada; usado para
// iteração reversa
__perdiz_size __perdiz_prevch32(__perdiz_texto texto, __perdiz_size i);

// Retorna o codepoint que começa no i-ésimo byte
__perdiz_carac __perdiz_getch32(__perdiz_texto texto, __perdiz_size i);

// Codifica um codepoint em um buffer como UTF-8
void __perdiz_encode_utf8(__perdiz_carac ch, char enc[5]);

// Arena de strings dinamicamente alocadas
struct string_arena {
    struct string_region *first, *last;
    __perdiz_size capacity;
};

void __perdiz_string_arena_init(struct string_arena *ar);
void __perdiz_string_arena_free(struct string_arena *ar);

// Copia um buffer terminado com 0 para a arena
__perdiz_texto __perdiz_string_arena_copy(struct string_arena *ar,
        __perdiz_texto buf);

// Aloca um buffer de tamanho específico na arena (deixa espaço para o '\0')
__perdiz_texto __perdiz_string_arena_new(struct string_arena *ar,
        __perdiz_size size);

// Valores dinamicamente tipados -----------------------------------------------

typedef enum {
    __perdiz_TIPO_inteiro,
    __perdiz_TIPO_real,
    __perdiz_TIPO_lógico,
    __perdiz_TIPO_caractere,
    __perdiz_TIPO_texto,
} __perdiz_tipo;

typedef struct {
    __perdiz_tipo tipo;
    union {
        int32_t inteiro;
        double real;
        bool lógico;
        __perdiz_carac caractere;
        __perdiz_texto texto;
    } as;
} __perdiz_qualquer;

#define __perdiz_qualquer_from_inteiro(x) \
    (__perdiz_qualquer){ .tipo = __perdiz_TIPO_inteiro, .as.inteiro = (x) }

#define __perdiz_qualquer_from_real(x) \
    (__perdiz_qualquer){ .tipo = __perdiz_TIPO_real, .as.real = (x) }

#define __perdiz_qualquer_from_lógico(x) \
    (__perdiz_qualquer){ .tipo = __perdiz_TIPO_lógico, .as.lógico = (x) }

#define __perdiz_qualquer_from_caractere(x) \
    (__perdiz_qualquer){ .tipo = __perdiz_TIPO_caractere, .as.caractere = (x) }

#define __perdiz_qualquer_from_texto(x) \
    (__perdiz_qualquer){ .tipo = __perdiz_TIPO_texto, .as.texto = (x) }

// Entrada e saída -------------------------------------------------------------

int32_t leia_inteiro();
double leia_real();
__perdiz_carac leia_caractere();
__perdiz_texto leia_linha();

void escreva(__perdiz_texto fmt, ...);

// Manipulação e operadores de strings -----------------------------------------

bool __perdiz_texto_eq(__perdiz_texto t1, __perdiz_texto t2);

int32_t tamanho(__perdiz_texto t);
int32_t tamanho_bytes(__perdiz_texto t);
__perdiz_texto concatena(__perdiz_texto t1, __perdiz_texto t2);

#endif // __perdiz_PRELUDE_H
