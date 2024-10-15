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

// Essa macro verifica se seus argumentos são tipos compatíveis entre si. Os
// valores numéricos associados a cada elemento da enum tipo foram
// deliberadamente selecionados para que essa lógica funcione
#define TIPO_ACEITO(tipo0, tipo1) ((tipo0) & (tipo1))

// Representações textuais dos tipos, definidas no arquivo src/enums.cpp. Ao
// modificar a enumeração acima, seja responsável e atualize essa função também.
// NOTA: utiliza-se aqui uma função em vez de um vetor pois os valores não são
// sequenciais.
const char *tipo_text(Tipo t);

#endif // RASCUNHO_TIPOS_H
