#pragma once

// Algumas verificações semânticas devem, necessariamente, ser feitas após a
// análise sintática do programa. São, em sua maioria, bastante simples, e
// operam basicamente sobre a tabela de símbolos. Agrupei-as aqui para
// mantê-las separadas de outros componentes.

#include "diag.h"
#include "def/prog_desc.h"

// Executa todas as verificações semânticas
void sem_check_all(const ProgramDesc *prog, DiagVec *diags);
