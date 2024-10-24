#ifndef RASCUNHO_TIPOS_H
#define RASCUNHO_TIPOS_H

// Tipos nativos da linguagem
enum Tipo : int {
    TIPO_AUSENTE = 0 , // inválido
    TIPO_INTEIRO     ,
    TIPO_REAL        ,
    TIPO_LOGICO      ,
    TIPO_CARACTERE   ,
    TIPO_TEXTO       ,
    NUM_TIPOS        ,
};

// Representações textuais dos tipos, definidas no arquivo src/data.cpp. Ao
// modificar a enumeração acima, seja responsável e atualize essa função também.
extern const char *tipo_text [NUM_TIPOS];

namespace tipo {

    // Formas de verificação de tipos
    enum Checking {
        CHECK_NUMERICO = 0,
        CHECK_LOGICO,
        CHECK_EQUAL,
    };

    // Formas de determinação do tipo do resultado de uma operação a partir
    // dos tipos dos seus operandos
    enum Result {
        RES_NUMERICO = 0,
        RES_INTEIRO,
        RES_REAL,
        RES_LOGICO,
    };

};

#endif // RASCUNHO_TIPOS_H
