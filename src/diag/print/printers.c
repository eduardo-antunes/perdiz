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

#include <stdio.h>  // IWYU pragma: keep
#include <stddef.h>

#include "sym.h"
#include "tipos.h"
#include "string/view.h"
#include "utils/unicode.h"

#include "diag.h"
#include "diag/print.h"

void diag_message_print(const Diagnostic *d) {
    eprintf("%s", d->as.message);
}

void diag_message_s_print(const Diagnostic *d) {
    eprintf("%s", d->as.message_s.message);
}

void diag_utf8_error_print(const Diagnostic *d) {
    const char *msg = unicode_error_msg(d->as.utf8_error);
    eprintf("codificação utf-8 inválida (erro: %s)", msg);
}

void diag_unrecognized_print(const Diagnostic *d) {
    char enc[5];
    unicode_encode_utf8(d->as.unrecognized, enc);
    eprintf("caractere não reconhecido '%s'", enc);
}

void diag_invalid_escape_print(const Diagnostic *d) {
    char enc[5];
    unicode_encode_utf8(d->as.unrecognized, enc);
    eprintf("sequência de escape '\\%s' é inválida", enc);
}

void diag_should_not_be_const_print(const Diagnostic *d) {
    eprintf("identificadores em maiúsculas são reservados para constantes");
}

// -----------------------------------------------------------------------------

void token_eprint(TipoToken tok) {
    switch(tok) {
    case TOK_inteiro:
    case TOK_real:
    case TOK_logico:
    case TOK_texto:
    case TOK_ident:
        eprintf("um %s", token_text[tok]);
        break;
    case TOK_const:
        eprintf("uma %s", token_text[tok]);
        break;
    case TOK_end:
        eprintf("%s", token_text[tok]);
        break;
    default:
        eprintf("'%s'", token_text[tok]);
    }
}

void diag_unexpected_tok_print(const Diagnostic *d) {
    eprintf("não esperava encontrar ");
    token_eprint(d->as.unexpected_tok.obtained);
    eprintf(" nessa posição");
}

void diag_unexpected_tok_var_print(const Diagnostic *d) {
    eprintf("não esperava encontrar ");
    token_eprint(d->as.unexpected_tok_var.obtained);
    eprintf(" nessa posição");
}

void diag_unexpected_tok_msg_print(const Diagnostic *d) {
    eprintf("não esperava encontrar ");
    token_eprint(d->as.unexpected_tok_msg.obtained);
    eprintf(" nessa posição");
}

// -----------------------------------------------------------------------------

void diag_unexpected_type_print(const Diagnostic *d) {
    eprintf("não esperava encontrar um valor do tipo ");
    tipo_print(stderr, d->as.unexpected_type.obtained);
}

void diag_unexpected_type_msg_print(const Diagnostic *d) {
    eprintf("não esperava encontrar um valor do tipo ");
    tipo_print(stderr, d->as.unexpected_type_msg.obtained);
}

void diag_invalid_type_conv_print(const Diagnostic *d) {
    eprintf("conversão de tipo inválida");
}

// -----------------------------------------------------------------------------

static const char *categoria_sym_text[] = {
    [ SYM_var   ] = "variável"  ,
    [ SYM_const ] = "constante" ,
    [ SYM_func  ] = "função"    ,
    [ SYM_tipo  ] = "estrutura" ,
};

void diag_undefined_ref_print(const Diagnostic *d) {
    eprintf("%s %s não está definida nesse ponto do código",
            categoria_sym_text[d->as.sym_err.cat],
            SV_fmt(d->as.sym_err.name));
}

void diag_redeclaration_print(const Diagnostic *d) {
    eprintf("%s %s já havia sido declarada nesse escopo",
            categoria_sym_text[d->as.sym_err.cat],
            SV_fmt(d->as.sym_err.name));
}

void diag_unknown_type_print(const Diagnostic *d) {
    eprintf("impossível determinar o tipo da %s %s",
            categoria_sym_text[d->as.sym_err.cat],
            SV_fmt(d->as.sym_err.name));
}

void diag_out_of_bounds_print(const Diagnostic *d) {
    eprintf("índice negativo ou fora dos limites do tamanho do vetor");
}

void diag_no_such_field_print(const Diagnostic *d) {
    eprintf("a estrutura %s não possui nenhum campo chamado %s",
            SV_fmt(d->as.no_such_field.tipo_name),
            SV_fmt(d->as.no_such_field.field_name));
}

// -----------------------------------------------------------------------------

void diag_not_func_print(const Diagnostic *d) {
    eprintf("%s %s não pode ser chamada como função",
            categoria_sym_text[d->as.sym_err.cat],
            SV_fmt(d->as.sym_err.name));
}

void diag_incomp_redecl_print(const Diagnostic *d) {
    eprintf("redeclaração incompatível da %s %s",
            categoria_sym_text[d->as.sym_err.cat],
            SV_fmt(d->as.sym_err.name));
}

void diag_wrong_arg_count_print(const Diagnostic *d) {
    eprintf("número incorreto de argumentos para a função %s",
            SV_fmt(d->as.wrong_arg_count.name));
}

void diag_wrong_return_print(const Diagnostic *d) {
    Tipo esperado = d->as.wrong_return.expected,
         obtido = d->as.wrong_return.obtained;
    if(tipo_contains_s(TIPO_vazio, esperado))
        eprintf("não esperava um valor de retorno");
    else if(tipo_contains_s(TIPO_vazio, obtido))
        eprintf("esperava um valor de retorno");
    else {
        eprintf("não esperava encontrar um valor do tipo ");
        tipo_print(stderr, obtido);
    }
}

void diag_missing_return_print(const Diagnostic *d) {
    eprintf("%s %s não possui um retorno",
            categoria_sym_text[d->as.sym_err.cat],
            SV_fmt(d->as.sym_err.name));
}

void diag_no_such_arg_print(const Diagnostic *d) {
    eprintf("a função %s"
            " não possui nenhum parâmetro chamado %s",
            SV_fmt(d->as.no_such_arg.func_name),
            SV_fmt(d->as.no_such_arg.param_name));
}
