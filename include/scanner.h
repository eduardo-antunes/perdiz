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

#include <stdint.h>

#include "config.h"
#include "diag.h"
#include "def/loc.h"
#include "def/tokens.h"

#include "string/view.h"
#include "string/repo.h"
#include "utils/unicode.h"

#define END '\0'

// Estado da análise léxica
typedef struct {
    const Config *config;
    StringRepo *strings; // strings internalizadas
    DiagVec *diags;      // para emissão de diagnósticos
    const char *start;   // aponta para o primeiro caracte do token
    int length;          // tamanho do texto atual, em bytes
    int line;            // linha atual
    int col, end_col;    // colunas de início e fim do texto atual
    TokValue val;        // valor do último token emitido
} ScanState;

void scan_init(ScanState *s, const Config *config, StringRepo *str,
        DiagVec *diags, const char *source_code);

// Analisa o código a partir da posição atual e produz um único token,
// avançando o scaneamento no processo
Token scan_token(ScanState *s);

// Analisa todo o código imprimindo os tokens. Eventualmente útil para debug
void tokenize(const char *source_code);

// -----------------------------------------------------------------------------

// Retorna o texto do último token emitido
StringView scan_text(const ScanState *s);

// Avança o escaneamento para o próximo codepoint, retornando o primeiro
// caractere consumido no avanço
void scan_advance(ScanState *s);

// Retorna o caractere atual
char scan_peek(const ScanState *s);

// Retorna o primeiro codepoint válido encontrado; pode avançar o escaneamento
// em casos de erro (que são bastante raros)
ch32 scan_peek32(ScanState *s);

Loc scan_loc(const ScanState *s); // localização atual

// Cria um token completo usando a localização atual
Token scan_mktok(const ScanState *s, TipoToken tok);

// Ajusta o estado da análise léxica para que seu ponto de início esteja no
// começo do próximo token. Ignora, portanto, espaço em branco e comentários.
// Retorna a quantidade de codepoints ignorados antes da primeira quebra de
// linha (uma informação com uma utilidade muito específica)
int scan_sync(ScanState *s);

Token scan_number(ScanState *s);

Token scan_char_literal(ScanState *s);

Token scan_text_literal(ScanState *s);

Token scan_identifier(ScanState *s, ch32 start);
