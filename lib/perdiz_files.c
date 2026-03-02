#include <stdarg.h>
#include "perdiz_files.h"
#include "perdiz_prelude.h"
#include "perdiz_internals.h"

Arquivo arquivo_abra(__perdiz_texto caminho, int modo) {
  const char* mode;
  if(modo == ESCRITA) mode = "w";
  else mode = "r";
  return fopen(caminho.text,  mode);
}


// -----------------------------------------------------------------------------

int32_t arquivo_leia_inteiro(Arquivo a) {
    int32_t x;
    // Qualquer quebra de linha antes da entrada é consumida
    fscanf(a, "\n");
    fscanf(a, "%" SCNd32, &x);
    return x;
}

double arquivo_leia_real(Arquivo a) {
    double x;
    fscanf(a, "\n");
    fscanf(a, "%lf", &x);
    return x;
}

__perdiz_carac arquivo_leia_caractere(Arquivo a) {
    fscanf(a, "\n");
    __perdiz_texto linha = arquivo_leia_linha(a);
    return __perdiz_getch32(linha, 0);
}

#define N 1024

__perdiz_texto arquivo_leia_linha(Arquivo a) {
    char buf[N];
    fgets(buf, N, a);
    __perdiz_size i = strcspn(buf, "\r\n");
    buf[i] = '\0';

    __perdiz_texto texto = { .text = buf, .len = i };
    return __perdiz_string_arena_copy(&__perdiz_string_arena, texto);
}


void __perdiz_arquivo_escreva_va(Arquivo a, __perdiz_texto fmt, int nargs, va_list args) {
    char enc[5];
    char buf[N]; // buffer de saída
    int n = 0;   // contagem do buffer de saída
    int arg = 0; // contador de quantos argumentos são necessários de fato

    for(__perdiz_size i = 0; i < fmt.len; ++i) {
        if(i < fmt.len - 1 && fmt.text[i] == '{' && fmt.text[i + 1] == '}') {
            // Antes de mais nada, damos um flush no buffer
            if(n != 0) {
                fprintf(a, "%.*s", n, buf);
                n = 0;
            }
            if(arg < nargs) {
                __perdiz_qualquer val = va_arg(args, __perdiz_qualquer);
                switch(val.tipo) {
                case __perdiz_TIPO_inteiro:
                    fprintf(a, "%d", val.as.inteiro);
                    break;
                case __perdiz_TIPO_real:
                    fprintf(a, "%g", val.as.real);
                    break;
                case __perdiz_TIPO_lógico:
                    fprintf(a, "%s", val.as.lógico ? "verdadeiro" : "falso");
                    break;
                case __perdiz_TIPO_caractere:
                    __perdiz_encode_utf8(val.as.caractere, enc);
                    fprintf(a, "%s", enc);
                    break;
                case __perdiz_TIPO_texto:
                    fprintf(a, "%s", val.as.texto.text);
                    break;
                }
            }
            i += 1; // pula '}'
            arg += 1; // conta o argumento
            continue;
        }
        // Se o buffer estiver basicamente cheio, damos flush
        if(n + 1 > N) {
            fprintf(a, "%.*s", n, buf);
            n = 0;
        }
        buf[n++] = fmt.text[i];
    }
    if(n != 0) {
        printf("%.*s", n, buf);
        n = 0;
    }
    if(arg != nargs)
        __perdiz_aviso_args("escreva", arg + 1, nargs + 1);
}

void arquivo_escreva(Arquivo a, __perdiz_texto fmt, int nargs, ...) {
    va_list args;
    va_start(args, nargs);
    __perdiz_arquivo_escreva_va(a, fmt, nargs, args);
    va_end(args);
  
}

void arquivo_escreval(Arquivo a, __perdiz_texto fmt, int nargs, ...) {
    va_list args;
    va_start(args, nargs);
    __perdiz_arquivo_escreva_va(a, fmt, nargs, args);
    va_end(args);
    fputs("\n", a);
}

void escreva(__perdiz_texto fmt, int nargs, ...) {
    va_list args;
    va_start(args, nargs);
    __perdiz_arquivo_escreva_va(stdout, fmt, nargs, args);
    va_end(args);
}

void escreval(__perdiz_texto fmt, int nargs, ...) {
    va_list args;
    va_start(args, nargs);
    __perdiz_arquivo_escreva_va(stdout, fmt, nargs, args);
    puts("");
    va_end(args);
}

#undef N

// -----------------------------------------------------------------------------
int32_t leia_inteiro() {
  return arquivo_leia_inteiro(stdin);
}
double leia_real() {
  return arquivo_leia_real(stdin);
}
__perdiz_carac leia_caractere() {
  return arquivo_leia_caractere(stdin);
}
__perdiz_texto leia_linha() {
  return arquivo_leia_linha(stdin);
}


void arquivo_feche(Arquivo f) {
  fclose(f);
}

