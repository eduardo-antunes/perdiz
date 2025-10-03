#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>

#include <stdarg.h>
#include <string.h>
#include <utf8proc.h>
#include "perdiz_prelude.h"

struct string_arena __perdiz_string_arena;

void __perdiz_prelude_init() {
    __perdiz_string_arena_init(&__perdiz_string_arena);
}

void __perdiz_prelude_free() {
    __perdiz_string_arena_free(&__perdiz_string_arena);
}

// -----------------------------------------------------------------------------

#define ESC "\033"
#define COLOR_reset  ESC "[0m"
#define COLOR_red    ESC "[0;31m"
#define COLOR_yellow ESC "[0;33m"

static void __perdiz_erro(const char *msg) {
    fprintf(stderr, COLOR_red "[!] Erro: " COLOR_reset "%s\n", msg);
    exit(64);
}

static void __perdiz_aviso_args(const char *name, int expected, int got) {
    fprintf(stderr, COLOR_yellow "[!] Aviso: " COLOR_reset "%s esperava"
            " %d argumentos, recebeu %d\n", name, expected, got);
}

#undef ESC
#undef COLOR_reset
#undef COLOR_red
#undef COLOR_yellow

static void *__perdiz_realloc(void *ptr, __perdiz_size n, __perdiz_size size) {
    if(n == 0 || size == 0) {
        if(ptr != NULL) free(ptr);
        return NULL;
    }
    void *new_ptr = realloc(ptr, n * size);
    if(new_ptr == NULL)
        __perdiz_erro("sem memória suficiente");
    return new_ptr;
}

// -----------------------------------------------------------------------------

__perdiz_size __perdiz_len_utf8(__perdiz_texto texto, __perdiz_size i) {
    char ch = texto.text[i];
    return utf8proc_utf8class[(utf8proc_uint8_t) ch];
}

#define utf8_trail(ch) (((ch) & 0xc0) == 0x80)

__perdiz_size __perdiz_prevch32(__perdiz_texto texto, __perdiz_size i) {
    if(i <= 0) return -1;
    i -= 1;
    while(i >= 0 && utf8_trail(texto.text[i]))
        i -= 1;
    return i;
}

#undef utf8_trail

__perdiz_carac __perdiz_getch32(__perdiz_texto texto, __perdiz_size i) {
    __perdiz_carac ch;
    const char *ptr = &texto.text[i];
    utf8proc_ssize_t err = utf8proc_iterate((utf8proc_uint8_t*) ptr, -1, &ch);
    if(err < 0) __perdiz_erro(utf8proc_errmsg(err));
    return ch;
}

void __perdiz_encode_utf8(__perdiz_carac ch, char enc[5]) {
    int n = utf8proc_encode_char(ch, (utf8proc_uint8_t *) enc);
    enc[n] = '\0';
}

// -----------------------------------------------------------------------------

struct string_region {
    struct string_region *next;
    __perdiz_size count, capacity;
    char contents[];
};

static struct string_region *__perdiz_string_region_new(__perdiz_size cap) {
    struct string_region *r = __perdiz_realloc(NULL, 1,
            sizeof(struct string_region) + cap * sizeof(char));
    r->count = 0;
    r->capacity = cap;
    r->next = NULL;
    return r;
}

void __perdiz_string_arena_init(struct string_arena *ar) {
    ar->first = ar->last = NULL;
    ar->capacity = 0;
}

void __perdiz_string_arena_free(struct string_arena *ar) {
    struct string_region *ptr = ar->first, *aux;
    while(ptr != NULL) {
        aux = ptr->next;
        __perdiz_realloc(ptr, 0, 0);
        ptr = aux;
    }
    __perdiz_string_arena_init(ar);
}

__perdiz_texto __perdiz_string_arena_copy(struct string_arena *ar,
        __perdiz_texto buf) {
    __perdiz_size n = buf.len;
    __perdiz_texto val = __perdiz_string_arena_new(ar, n);
    memcpy(val.text, buf.text, n);
    val.text[n] = '\0';
    return val;
}

__perdiz_texto __perdiz_string_arena_new(struct string_arena *ar,
        __perdiz_size size) {
    struct string_region *region = ar->first;
    while(region != NULL) {
        if(region->count + size + 1 <= region->capacity)
            break;
        region = region->next;
    }
    if(region == NULL) {
        __perdiz_size cap = (ar->capacity == 0) ? 1024 : ar->capacity;
        if(cap < size + 1) cap = size + 1;
        region = __perdiz_string_region_new(cap);

        if(ar->last != NULL) {
            ar->last->next = region;
            ar->last = region;
        } else ar->first = ar->last = region;
        ar->capacity += cap;
    }
    char *ptr = &region->contents[region->count];
    region->count += size + 1;
    ptr[0] = '\0';
    ptr[size] = '\0';
    return (__perdiz_texto){ .text = ptr, .len = size };
}

// -----------------------------------------------------------------------------

int32_t leia_inteiro() {
    int32_t x;
    scanf("%" SCNd32, &x);
    return x;
}

double leia_real() {
    double x;
    scanf("%lf", &x);
    return x;
}

__perdiz_carac leia_caractere() {
    // Qualquer quebra de linha antes da entrada é consumida
    scanf("\n");
    __perdiz_texto linha = leia_linha();
    return __perdiz_getch32(linha, 0);
}

#define N 1024

__perdiz_texto leia_linha() {
    char buf[N];
    fgets(buf, N, stdin);
    __perdiz_size i = strcspn(buf, "\r\n");
    buf[i] = '\0';

    __perdiz_texto texto = { .text = buf, .len = i };
    return __perdiz_string_arena_copy(&__perdiz_string_arena, texto);
}

void escreva(__perdiz_texto fmt, int nargs, ...) {
    char enc[5];
    char buf[N]; // buffer de saída
    int n = 0;   // contagem do buffer de saída
    int arg = 0; // contador de quantos argumentos são necessários de fato

    va_list args;
    va_start(args, nargs);
    for(__perdiz_size i = 0; i < fmt.len; ++i) {
        if(i < fmt.len - 1 && fmt.text[i] == '{' && fmt.text[i + 1] == '}') {
            // Antes de mais nada, damos um flush no buffer
            if(n != 0) {
                printf("%.*s", n, buf);
                n = 0;
            }
            if(arg < nargs) {
                __perdiz_qualquer val = va_arg(args, __perdiz_qualquer);
                switch(val.tipo) {
                case __perdiz_TIPO_inteiro:
                    printf("%d", val.as.inteiro);
                    break;
                case __perdiz_TIPO_real:
                    printf("%g", val.as.real);
                    break;
                case __perdiz_TIPO_lógico:
                    printf("%s", val.as.lógico ? "verdadeiro" : "falso");
                    break;
                case __perdiz_TIPO_caractere:
                    __perdiz_encode_utf8(val.as.caractere, enc);
                    printf("%s", enc);
                    break;
                case __perdiz_TIPO_texto:
                    printf("%s", val.as.texto.text);
                    break;
                }
            }
            i += 1; // pula '}'
            arg += 1; // conta o argumento
            continue;
        }
        // Se o buffer estiver basicamente cheio, damos flush
        if(n + 1 > N) {
            printf("%.*s", n, buf);
            n = 0;
        }
        buf[n++] = fmt.text[i];
    }
    if(n != 0) {
        printf("%.*s", n, buf);
        n = 0;
    }
    va_end(args);
    if(arg != nargs)
        __perdiz_aviso_args("escreva", arg + 1, nargs + 1);
}

#undef N

// -----------------------------------------------------------------------------

bool __perdiz_texto_eq(__perdiz_texto t1, __perdiz_texto t2) {
    if(t1.len != t2.len) return false;
    return strncmp(t1.text, t2.text, t1.len) == 0;
}

int32_t tamanho_bytes(__perdiz_texto t) {
    return t.len;
}

int32_t tamanho(__perdiz_texto t) {
    int32_t tam = 0;
    for(int32_t i = 0; i < t.len; i += __perdiz_len_utf8(t, i))
        tam += 1;
    return tam;
}

__perdiz_texto concatena(__perdiz_texto t1, __perdiz_texto t2) {
    if(t1.len <= 0) return t2;
    if(t2.len <= 0) return t1;
    __perdiz_texto res = __perdiz_string_arena_new(&__perdiz_string_arena,
            t1.len + t2.len);
    memcpy(res.text, t1.text, t1.len);
    memcpy(&res.text[t1.len], t2.text, t2.len);
    return res;
}
