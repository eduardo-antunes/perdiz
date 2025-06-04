#include <stddef.h>
#include <stdbool.h>
#include <inttypes.h>

#define P(x) __rasc_##x

typedef int32_t P(carac);
typedef struct {
    const char *text;
    size_t len;
} P(texto);

#undef P

#ifdef INICIO
int início();
int main() {
    return início();
}
#endif // INICIO

// -----------------------------------------------------------------------------

