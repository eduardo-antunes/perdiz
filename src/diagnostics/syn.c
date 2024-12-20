#include <stddef.h>
#include "tokens.h"

#include "diagnostics/core.h"
#include "diagnostics/syn.h"

// Escolhe a maneira apropriada de imprimir um token por si só
static void print_token(FILE *log, TipoToken tok_tipo) {
    switch(tok_tipo) {
        case TOK_end:
            fprintf(log, "%s", token_text[tok_tipo]);
            break;
        case TOK_inteiro:
        case TOK_real:
        case TOK_logico:
        case TOK_texto:
        case TOK_ident:
            fprintf(log, "um %s", token_text[tok_tipo]);
            break;
        case TOK_const:
            fprintf(log, "uma %s", token_text[tok_tipo]);
            break;
        default:
            fprintf(log, "'%s'", token_text[tok_tipo]);
    }
}

void print_unexpected_tok(const DiagContext *ctx, const Diagnostic *diag) {
    fprintf(ctx->log, "não esperava encontrar ");
    print_token(ctx->log, diag->as.unexpected_tok.obtained);
    fprintf(ctx->log, " nessa posição");
}

void suggest_unexpected_tok(const DiagContext *ctx, const Diagnostic *diag) {
    fprintf(ctx->log, "Em vez disso, esperava ");
    for(size_t i = 0; i < diag->as.unexpected_tok.num_expected; ++i) {
        if(i == diag->as.unexpected_tok.num_expected - 1)
            // Última possibilidade esperada
            fprintf(ctx->log, " ou ");
        else if(i != 0) fprintf(ctx->log, ", ");
        print_token(ctx->log, diag->as.unexpected_tok.expected[i]);
    }
}

void print_unexpected_tok_msg(const DiagContext *ctx, const Diagnostic *diag) {
    fprintf(ctx->log, "não esperava encontrar ");
    print_token(ctx->log, diag->as.unexpected_tok_msg.obtained);
    fprintf(ctx->log, " nessa posição");
}

void suggest_unexpected_tok_msg(const DiagContext *ctx, const Diagnostic *diag) {
    fprintf(ctx->log, "Em vez disso, esperava %s",
            diag->as.unexpected_tok_msg.expected_msg);
}
