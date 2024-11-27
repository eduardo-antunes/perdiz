#pragma once

#include <stdint.h>

#include "loc.h"
#include "tokens.h"
#include "unicode.h"
#include "diagnostics.h"

#include "utils/strings.h"
#include "utils/string_repo.h"
#include "utils/generic_vec.h"

#define END '\0'

// Estado da análise léxica
typedef struct {
    StringRepo *strings; // para strings e identificadores
    GenericVec *diagnostics; // para emissão de diagnósticos

    const char *start; // aponta para o primeiro caracte do token
    size_t length; // tamanho do token atual, em bytes

    size_t line; // linha atual
    size_t col, end_col; // colunas de início e fim do token atual

    // Valores concretos associados aos últimos tokens literais processados
    const StringView *last_text; // internalizado
    double last_real;
    int64_t last_integral;
} ScanState;

// Interface -------------------------------------------------------------------

void scan_init(ScanState *s, const char *source_code,
        StringRepo *strings, GenericVec *diagnostics);

// Analisa o código a partir da posição atual e produz um único token,
// avançando o scaneamento no processo
Token scan_get_token(ScanState *s);

// Retorna o texto do último token emitido
StringView scan_get_text(const ScanState *s);

// Utilitários privados --------------------------------------------------------

// Avança o escaneamento para o próximo codepoint, retornando o primeiro
// caractere consumido no avanço
char scan_advance(ScanState *s);

// Retorna o caractere atual
char scan_peek(const ScanState *s);

// Retorna o primeiro codepoint válido encontrado; pode avançar o escaneamento
// em casos de erro (que são bastante raros)
ch32 scan_peek32(ScanState *s);

Loc scan_loc(const ScanState *s); // localização atual

// Cria um token completo usando a localização atual
Token scan_make_token(const ScanState *s, TipoToken tok);

void scan_report(ScanState *s, Diagnostic *d); // reporta diagnóstico

// Ajusta o estado da análise léxica para que seu ponto de início esteja no
// começo do próximo token. Ignora, portanto, espaço em branco e comentários.
// Retorna a quantidade de codepoints ignorados antes da primeira quebra de
// linha (uma informação com uma utilidade muito específica)
size_t scan_sync(ScanState *s);

Token scan_number(ScanState *s);

Token scan_text_literal(ScanState *s);

Token scan_identifier(ScanState *s, ch32 start);
