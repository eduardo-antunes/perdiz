#ifndef __perdiz_FILE_H
#define __perdiz_FILE_H

#include "perdiz_prelude.h"
#include <stdio.h>

typedef FILE* Arquivo;

typedef enum {
  LEITURA = 0,
  ESCRITA = 1,
} ModoArquivo ;

Arquivo arquivo_abra(__perdiz_texto caminho, int modo);

int32_t arquivo_leia_inteiro(Arquivo a);
double arquivo_leia_real(Arquivo a);
__perdiz_carac arquivo_leia_caractere(Arquivo a);
__perdiz_texto arquivo_leia_linha(Arquivo a);

void arquivo_escreva(Arquivo a, __perdiz_texto fmt, int nargs, ...);
void arquivo_escreval(Arquivo a, __perdiz_texto fmt, int nargs, ...);

void arquivo_feche(Arquivo f);

// Entrada e saída -------------------------------------------------------------
int32_t leia_inteiro();
double leia_real();
__perdiz_carac leia_caractere();
__perdiz_texto leia_linha();

void escreva(__perdiz_texto fmt, int nargs, ...);
void escreval(__perdiz_texto fmt, int nargs, ...);




#endif
