#pragma once

#include "generic_vec.h"
#include "symbols/core.h"

// Representação de uma chamada de função na AST. Isso é definido aqui, em um
// arquivo separado, porque chamadas existem tanto em um contexto de expressão
// quanto como simples instruções cujo valor de retorno é ignorado
typedef struct {
    SymbolId sym;
    GenericVec *args; // expressões (por valor) ou lvals (por referência)
} FunCall;
