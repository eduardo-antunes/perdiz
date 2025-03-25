#include "ast/core.h"
#include "generic_vec.h"
#include "parser.h"
#include "tokens.h"
#include "ast/stmt.h"

#include "tipos.h"
#include "diagnostics/core.h"
#include "diagnostics/init_utils.h"

// Processa uma única declaração na forma <identificador> [tipo] = <valor>
static Stmt *seja_decl(ParseState *p) {
    bool is_const;
    switch(p->current_tok.tipo) {
        case TOK_ident: is_const = false; break;
        case TOK_const: is_const = true; break;
        default:
            if(!p->panic) diag_unexpected_tok_msg(p->diagnostics,
                    p->current_tok, "um identificador");
            p->panic = true;
            return NULL;
    }
    StringView name = p->scan.last_texto;
    SymbolId sym = env_resolve_current(&p->env, name);
    if(sym != NO_SYMBOL)
        diag_redeclaration(p->diagnostics, p->current_tok.loc, name, is_const);
    parse_advance_tok(p); // consome identificador

    // Anotação de tipo é completamente opcional. No entanto, quando é dada uma
    // anotação parcial, é necessário guardar essa informação para completá-la
    TipoAnota anota;
    Tipo tipo_anotado = parse_tipo(p, &anota);
    if(!parse_advance_expect(p, TOK_equal)) return NULL;

    ExprData expr_data;
    Expr *expr = parse_expr(p, &expr_data);
    if(expr == NULL) return NULL; // má formação sintática
    // Aqui, completamos o tipo anotado caso necessário
    if(anota == ANOTA_parcial && tipo_is_vetor(expr_data.tipo))
        tipo_vetor_copia(&tipo_anotado, expr_data.tipo);

    // Checamos se o tipo é compatível com o tipo anotado
    if(!tipo_contains(tipo_anotado, expr_data.tipo)) {
        diag_unexpected_type(p->diagnostics, expr_data, tipo_anotado);
        expr_data.tipo = TIPO_INVAL; // para indicar o erro
    }

    Valor const_val = VALOR_NULO;
    if(is_const) {
        // Espera-se que uma constante seja inicializada com uma expressão constante
        if(!expr_data.is_const)
            diag_message(p->diagnostics, expr_data.loc, SEV_error,
                    "esperava uma expressão constante");
        else const_val = valor_from_expr(expr); // pega valor calculado
    }

    // Criamos um novo símbolo no ambiente atual com o tipo da expressão
    // processada e retornamos a declaração
    sym = env_declare(&p->env, name, tipo_is_inval(tipo_anotado)
            ? expr_data.tipo : tipo_anotado, const_val);
    return stmt_seja_new(&p->ast, sym, expr);
}

Stmt *parse_seja(ParseState *p) {
    parse_advance_tok(p); // consome 'seja'
    Stmt *declara = seja_decl(p);
    if(declara == NULL || !parse_advance_if(p, TOK_comma))
        return declara; // declaração seja simples

    // Declaração seja múltipla
    GenericVec *decls = ast_vec_new(&p->ast);
    generic_vec_push(decls, declara);
    do {
        declara = seja_decl(p);
        if(declara == NULL) return NULL;
        generic_vec_push(decls, declara);
    } while(parse_advance_if(p, TOK_comma));
    return stmt_block_new(&p->ast, decls);
}
