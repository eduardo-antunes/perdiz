#ifndef PERDIZ_PRELUDE_H
#define PERDIZ_PRELUDE_H

#define P(name) __perdiz_##name

#include <stddef.h>
#include <stdbool.h>
#include <inttypes.h>
#include <string.h>

typedef int32_t P(carac);
typedef struct {
    const char *text;
    size_t len;
} P(texto);

#define __perdiz_make_texto(texto) \
    (__perdiz_texto){ .text = texto, .len = strlen(texto) }

#endif // PERDIZ_PRELUDE_H
