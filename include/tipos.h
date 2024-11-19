#ifndef RASCUNHO_TIPOS_H
#define RASCUNHO_TIPOS_H

#include <memory>

// Representação de um tipo genérico
struct Tipo {
    virtual ~Tipo() = default;
};

// Tipos primitivos da linguagem
enum Tipo_primitivo : int {
    TIPO_INVALIDO = 0 ,
    TIPO_INTEIRO      ,
    TIPO_REAL         ,
    TIPO_LOGICO       ,
    TIPO_CARACTERE    ,
    TIPO_TEXTO        ,
    NUM_TIPOS         ,
};

// Apenas um tipo primitivo no código-fonte
struct Tipo_simples : Tipo {
    Tipo_primitivo t;
    Tipo_simples(Tipo_primitivo t) : t(t) {}
};

// Um vetor corresponde a um tipo composto homogêneo; pode estar aninhado a
// uma profundidade arbitrária
struct Tipo_vetor : Tipo {
    int length;
    std::unique_ptr<Tipo> t;
    Tipo_vetor(int length, std::unique_ptr<Tipo> t)
        : length(length), t(std::move(t)) {}
};

// Representações textuais dos tipos primitivos, definidas no arquivo src/enums.cpp.
// Ao modificar a enumeração acima, seja responsável e atualize essa função também.
extern const char *tipo_primitivo_text [NUM_TIPOS];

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
