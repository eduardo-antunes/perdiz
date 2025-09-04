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

#include <assert.h>
#include <stdio.h> // IWYU pragma: keep

#include "diag.h"
#include "tipos.h"
#include "diag/print.h"

void diag_message_s_suggest(const Diagnostic *d) {
    eprintf("%s", d->as.message_s.suggest);
}

void diag_unexpected_tok_suggest(const Diagnostic *d) {
    eprintf("Em vez disso, esperava ");
    token_eprint(d->as.unexpected_tok.expected);
}

void diag_unexpected_tok_var_suggest(const Diagnostic *d) {
    eprintf("Em vez disso, esperava ");
    int n = d->as.unexpected_tok_var.num_expected;
    for(int i = 0; i < n; ++i) {
        if(i != 0) {
            if(i == n - 1) eprintf(" ou ");
            else eprintf(", ");
        }
        token_eprint(d->as.unexpected_tok_var.expected[i]);
    }
}

void diag_unexpected_tok_msg_suggest(const Diagnostic *d) {
    eprintf("Em vez disso, esperava %s",
            d->as.unexpected_tok_msg.expected_msg);
}

void diag_should_not_be_const_suggest(const Diagnostic *d) {
    eprintf("Use pelo menos uma letra minúscula em nomes de %s", d->as.message);
}

// -----------------------------------------------------------------------------

void diag_unknown_type_suggest(const Diagnostic *d) {
    eprintf("Use uma anotação de tipo completa ou uma expressão inicializadora");
}

void diag_out_of_bounds_suggest(const Diagnostic *d) {
    int tam = d->as.out_of_bounds;
    assert(tam >= 0 && "[!] Diagnóstico out of bounds inválido");
    if(tam == 0) {
        // Essa situação não faz o menor sentido (quem criaria um vetor de
        // tamanho 0?), mas é tecnicamente possível
        eprintf("Impossível acessar elementos em um vetor de tamanho 0");
        return;
    }
    if(tam == 1) {
        // Outra situação curiosa
        eprintf("O vetor tem tamanho 1. Esperava índice igual a 0");
        return;
    }
    eprintf("O vetor tem tamanho %d, esperava índice entre 0 e %d",
            tam, tam - 1);
}

void diag_wrong_arg_count_suggest(const Diagnostic *d) {
    int n = d->as.wrong_arg_count.expected;
    eprintf("Esperava %d argumento%s, obtive %d",
            n, (n == 1) ? "" : "s",
            d->as.wrong_arg_count.obtained);
}

void diag_wrong_return_suggest(const Diagnostic *d) {
    eprintf("A função %s foi declarada com tipo de retorno ",
            SV_fmt(d->as.wrong_return.name));
    tipo_print(stderr, d->as.wrong_return.expected);
}

void diag_missing_return_suggest(const Diagnostic *d) {
    eprintf("Adicione uma instrução retorne ao final do corpo da função");
}

// -----------------------------------------------------------------------------

void diag_unexpected_type_suggest(const Diagnostic *d) {
    eprintf("Em vez disso, esperava valor do tipo ");
    tipo_print(stderr, d->as.unexpected_type.expected);
}

void diag_unexpected_type_msg_suggest(const Diagnostic *d) {
    eprintf("Em vez disso, esperava %s",
            d->as.unexpected_type_msg.expected_msg);
}

void diag_invalid_type_conv_suggest(const Diagnostic *d) {
    Tipo dst = d->as.invalid_type_conv.dst;
    Tipo src = d->as.invalid_type_conv.src;
    if(tipo_contains_s(TIPO_logico, dst)) {
        eprintf("Em vez de converter para o tipo lógico, utilize "
                "operadores de comparação");
        return;
    }
    eprintf("Impossível converter valor do tipo ");
    tipo_print(stderr, src);
    eprintf(" para o tipo ");
    tipo_print(stderr, dst);
}

