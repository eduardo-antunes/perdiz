#pragma once

#include "loc.h"
#include "tokens.h"
#include "unicode.h"
#include "diagnostics.h"

#include "utils/generic_vec.h"
#include "utils/strings.h"

#define END '\0'

// Estado da análise léxica
typedef struct {
    GenericVec *diagnostics; // para emissão de diagnósticos

    const char *start; // aponta para o primeiro caracte do token
    int length; // tamanho do token atual, em bytes

    int line; // linha atual
    int col, end_col; // colunas de início e fim do token atual

    // Valores concretos associados aos últimos tokens literais processados
    double last_real;
    int last_integral;
} ScanState;

// Interface -------------------------------------------------------------------

void scan_init(ScanState *s, const char *source_code,
        GenericVec *diagnostics);

// Analisa o código a partir da posição atual e produz um único token,
// avançando o scaneamento no processo
Token scan_get_token(ScanState *s);

// Retorna o texto do último token emitido
StringView scan_get_text(const ScanState *s);

// Utilitários privados --------------------------------------------------------

// Avança o scaneamento para o próximo codepoint, retornando o primeiro
// caractere consumido no avanço
char scan_advance(ScanState *s);

// Retorna o caractere atual
char scan_peek(const ScanState *s);

// Retorna o primeiro codepoint válido encontrado; pode avançar o scaneamento
// em casos de erro (que são bastante raros)
ch32 scan_peek32(ScanState *s);

Loc scan_loc(const ScanState *s); // localização atual

// Cria um token completo usando a localização atual
Token scan_make_token(const ScanState *s, TipoToken tok);

void scan_report(ScanState *s, Diagnostic *d); // reporta diagnóstico

Token scan_number(ScanState *s);

Token scan_text_literal(ScanState *s);

Token scan_identifier(ScanState *s, ch32 start);
