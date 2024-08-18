#ifndef RASCUNHO_TIPOS_H
#define RASCUNHO_TIPOS_H

// Tipos nativos da linguagem
typedef enum : int {
    TIPO_INTEIRO = 0,
    TIPO_REAL,
    TIPO_LOGICO,
    TIPO_CARACTERE,
    TIPO_TEXTO,

    TIPO_DESCONHECIDO,
    NUM_TIPOS,
} Tipo;

// Representações textuais dos tipos, definidas no arquivo src/enums.cpp. Ao
// modificar a enumeração acima,seja responsável e atualize esse vetor também
extern const char *const tipo_text [NUM_TIPOS];

#endif // RASCUNHO_TIPOS_H
