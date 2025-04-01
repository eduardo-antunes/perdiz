#include <stdio.h>

#include "tipos.h"
#include "diag/core.h"
#include "diag/print.h"

void diag_message_s_suggest(const Diagnostic *d) {
    eprintf("%s", d->as.message_s.suggest);
}

// -----------------------------------------------------------------------------

void diag_unexpected_tok_suggest(const Diagnostic *d) {
    eprintf("Em vez disso, esperava ");
    token_eprint(d->as.unexpected_tok.expected);
}

void diag_unexpected_tok_var_suggest(const Diagnostic *d) {
    eprintf("Em vez disso, esperava ");
    size_t n = d->as.unexpected_tok_var.num_expected;
    for(size_t i = 0; i < n; ++i) {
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

// -----------------------------------------------------------------------------

void diag_wrong_arg_count_suggest(const Diagnostic *d) {
    int n = d->as.wrong_arg_count.expected;
    eprintf("Esperava %d argumento%s, obtive %d",
            n, (n == 1) ? "" : "s",
            d->as.wrong_arg_count.obtained);
}

void diag_wrong_return_suggest(const Diagnostic *d) {
    eprintf("A função " SV_FMT " foi declarada com tipo de retorno ",
            SV_ARG(d->as.wrong_return.name));
    tipo_print(stderr, d->as.wrong_return.expected);
}

void diag_unexpected_type_suggest(const Diagnostic *d) {
    eprintf("Em vez disso, esperava valor do tipo ");
    tipo_print(stderr, d->as.unexpected_type.expected);
}

void diag_unexpected_type_msg_suggest(const Diagnostic *d) {
    eprintf("Em vez disso, esperava %s",
            d->as.unexpected_type_msg.expected_msg);
}
