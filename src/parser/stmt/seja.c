#include "sym/core.h"
#include "tipos.h"
#include "parser.h"
#include "tokens.h"

#include "sym/env.h"
#include "generic_vec.h"

#include "ast/core.h"
#include "ast/stmt.h"

#include "utils.h"
#include "valor.h"
#include "diag/core.h"

// Processa uma única declaração na forma <identificador> [tipo] [= <valor>]
static Stmt *seja_decl(ParseState *p, bool global) {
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
    if(!is_const && global)
        diag_message_s(p->diagnostics, p->current_tok.loc, SEV_warning,
                "variáveis globais são uma péssima prática",
                "Prefira declarar somente constantes globais");
    CategoriaSym cat = is_const ? SYM_const : SYM_var;

    Loc name_loc = p->current_tok.loc;
    StringView name = p->current_tok.as.texto;
    SymbolId sym = env_resolve_current(&p->env, name);
    if(sym != NO_SYMBOL)
        diag_redeclaration(p->diagnostics, p->current_tok.loc, name, cat);
    parse_advance_tok(p); // consome identificador

    TipoData tipo_dat;
    Tipo tipo = parse_tipo(p, &tipo_dat);

    // É possível omitir a expressão inicializadora, desde que se respeitem
    // certas condições
    if(!parse_advance_if(p, TOK_equal)) {
        if(is_const) diag_message(p->diagnostics, name_loc, SEV_error,
                    "constantes devem ser inicializadas quando declaradas");
        if(tipo_dat.anota != ANOTA_completa) {
            // Informação de menos para a inferência do tipo
            diag_unknown_type(p->diagnostics, name_loc, name, cat);
            tipo = TIPO_INVAL; // não tem como saber mesmo
        }
        SymbolId sym = env_push_var(&p->env, name, tipo);
        return stmt_seja_new(&p->ast, sym, NULL);
    }
    ExprData expr_dat;
    Expr *expr = parse_expr(p, &expr_dat);
    if(expr == NULL) return NULL; // erro

    // Checamos se o tipo da expressão é compatível com o tipo anotado
    if(!tipo_contains(tipo, expr_dat.tipo)) {
        diag_unexpected_type(p->diagnostics, expr_dat, tipo);
        expr_dat.tipo = TIPO_INVAL; // para indicar o erro
    }
    // Anotações parciais vetoriais devem ter seu tipo completado
    else if(tipo_dat.anota == ANOTA_parcial) {
        if(tipo_vetor(expr_dat.tipo))
            tipo_vetor_cpy(&tipo, expr_dat.tipo);
        else diag_unknown_type(p->diagnostics, name_loc, name, cat);
    }

    tipo = tipo_inval(tipo) ? expr_dat.tipo : tipo;

    Valor val = VALOR_NULO;
    if(is_const) {
        if(!expr_dat.is_const)
            diag_message(p->diagnostics, expr_dat.loc, SEV_error,
                    "esperava uma expressão constante");
        else val = valor_from_expr(expr);
    }

    // Criamos um novo símbolo no ambiente atual com o tipo da expressão
    // processada e retornamos a declaração
    sym = (val.tipo == VALOR_nulo)
        ? env_push_var(&p->env, name, tipo)
        : env_push_const(&p->env, name, tipo, val);
    return stmt_seja_new(&p->ast, sym, expr);
}

Stmt *parse_seja(ParseState *p, bool allow_var) {
    parse_advance_tok(p); // consome 'seja'
    Stmt *declara = seja_decl(p, allow_var);
    if(declara == NULL || !parse_advance_if(p, TOK_comma))
        return declara; // declaração seja simples

    // Declaração seja múltipla
    GenericVec *decls = ast_vec_new(&p->ast);
    generic_vec_push(decls, declara);
    do {
        declara = seja_decl(p, allow_var);
        if(declara == NULL) return NULL;
        generic_vec_push(decls, declara);
    } while(parse_advance_if(p, TOK_comma));
    return stmt_block_new(&p->ast, decls);
}
