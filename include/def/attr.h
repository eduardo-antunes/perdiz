#pragma once

// Define os atributos sintetizados utilizados na análise semântica do código.
// Tecnicamente, atributos herdados também são utilizados, mas não representados
// de maneira tão explícita

#include "tipos.h"
#include "def/loc.h"
#include <stdbool.h>

// Atributos sintetizados para expressões
typedef struct {
    Loc loc;       // localização (para mensagens de erro)
    Tipo tipo;     // tipo de dados
    bool is_const; // é constante?
} ExprData;

// Atributos sintetizados para instruções
typedef struct {
    // Uma instrução é considerada um retorno lógico se ela poderia ser
    // subtituída por uma instrução retorne sem alterar o fato de a função em
    // que se encontra retornar em todos os caminhos ou não
    bool returns; // é um retorno lógico?
} StmtData;
