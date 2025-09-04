/*
Esse arquivo é parte do compilador da linguagem perdiz.
Copyright (C) 2025  Eduardo Antunes S. Vieira <eduardoantunes986@gmail.com>

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#pragma once

// Algumas verificações semânticas devem, necessariamente, ser feitas após a
// análise sintática do programa. São, em sua maioria, bastante simples, e
// operam basicamente sobre a tabela de símbolos. Agrupei-as aqui para
// mantê-las separadas de outros componentes.

#include "diag.h"
#include "def/prog_desc.h"

// Executa todas as verificações semânticas
void sem_check_all(const ProgramDesc *prog, DiagVec *diags);
