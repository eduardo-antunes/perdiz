#include "parser.h"
#include "tokens.h"

#include "ast/stmt.h"
#include "ast/func_call.h"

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
    if(anota == ANOTA_parcial && tipo_vetor(expr_data.tipo))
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
    sym = env_declare(&p->env, name, tipo_inval(tipo_anotado)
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

// Processa atribuição de um espaço de memória
static Stmt *atrib(ParseState *p, Lval *lval, const ExprData *lval_data) {
    ExprData expr_data;
    parse_advance_tok(p); // consome '='
    Expr *expr = parse_expr(p, &expr_data);
    if(lval_data->is_const)
        diag_message(p->diagnostics, lval_data->loc, SEV_error,
                "tentativa inválida de alterar o valor de uma constante");
    else if(!tipo_contains(lval_data->tipo, expr_data.tipo))
        diag_unexpected_type(p->diagnostics, expr_data, lval_data->tipo);
    return stmt_atrib_new(&p->ast, lval, expr);
}

Stmt *parse_atrib_or_func_call(ParseState *p) {
    const char *err_msg = "uma atribuição ou chamada de função";
    if(p->current_tok.tipo != TOK_ident
            && p->current_tok.tipo != TOK_const) {
        if(!p->panic) diag_unexpected_tok_msg(p->diagnostics,
                p->current_tok, err_msg);
        p->panic = true;
        return NULL;
    }
    FunCall f;
    ExprData lval_data;
    Token id = p->current_tok;
    Lval *lval = parse_lvalue(p, &lval_data);
    if(lval == NULL) return NULL;
    switch(p->current_tok.tipo) {
        case TOK_equal:
            return atrib(p, lval, &lval_data);
        case TOK_open_paren:
            f = parse_func_call(p, lval, lval_data.loc, NULL);
            return stmt_func_call_new(&p->ast, f);

        default:
            if(!p->panic) diag_unexpected_tok_msg(p->diagnostics, id, err_msg);
            p->panic = true;
            return NULL;
    }
}
