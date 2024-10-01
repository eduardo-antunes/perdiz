#ifndef RASCUNHO_TIPOS_H
#define RASCUNHO_TIPOS_H

// Tipos nativos da linguagem
enum Tipo : int {
    TIPO_AUSENTE   = 0, // desconhecido
    TIPO_INTEIRO   = 1,
    TIPO_REAL      = 2,
    TIPO_NUMERICO  = 3, // inteiro ou real
    TIPO_LOGICO    = 4,
    TIPO_CARACTERE = 8,
    TIPO_TEXTO     = 16,
};

// Os valores da  enumeração acima foram deliberadamente selecionados para
// permitir que essa macro funcione corretamente
#define TIPO_ACEITO(t, v) ((t) & (v))

#define NUM_TIPOS 7

// Representações textuais dos tipos, definidas no arquivo src/enums.cpp. Ao
// modificar a enumeração acima,seja responsável e atualize esse vetor também
extern const char *const tipo_text [NUM_TIPOS];

#endif // RASCUNHO_TIPOS_H
