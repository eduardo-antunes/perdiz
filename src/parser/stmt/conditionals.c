#include "ast.h"
#include "def/expr_data.h"
#include "diag.h"
#include "tipos.h"
#include "parser.h"

#include "ast/lval.h"
#include "ast/stmt.h"

#include "def/tokens.h"
#include "utils/ptr_vec.h"

Stmt *parse_se_senao(ParseState *p) {
    parse_advance_tok(p); // consome 'se'
    ExprData cond_dat;
    Expr *cond = parse_expr(p, &cond_dat);
    if(!tipo_contains_s(TIPO_logico, cond_dat.tipo))
        // Espera-se que a condição seja do tipo lógico
        diag_unexpected_type_sim(p->diags, cond_dat, TIPO_logico);

    Stmt *se = parse_block(p), *senao = NULL;
    if(parse_advance_if(p, TOK_senao)) {
        senao = (p->current_tok.tipo == TOK_se) ?
            parse_se_senao(p) : parse_block(p);
    }
    return stmt_se_senao_new(&p->ast, cond, se, senao);
}

// -----------------------------------------------------------------------------

// Sincronização no bloco de escolha
static void escolha_sync(ParseState *p) {
    while(p->panic) {
        switch(p->current_tok.tipo) {
            case TOK_caso:
            case TOK_padrao:
            case TOK_open_curly:
            case TOK_close_curly:
            case TOK_end:
                p->panic = false;
                break;
            default:
                parse_advance_tok(p);
        }
    }
}

typedef struct {
    Stmt *padrao;
    PtrVec *casos;
    Tipo t;           // tipo do lvalue sendo escolhido
    bool const_conds; // condições devem ser constantes?
} EscolhaUserdata;

// Processa um único caso da estrutura escolha-caso, apesar do nome
static bool escolha_caso(ParseState *p, EscolhaUserdata *data) {
    bool ok = true;
    bool padrao = false;
    static TipoToken start[] = { TOK_caso, TOK_padrao };
    switch(p->current_tok.tipo) {
        case TOK_caso:
            parse_advance_tok(p); // consome 'caso'
            break;
        case TOK_padrao:
            padrao = true;
            if(data->padrao != NULL)
                diag_message(p->diags, p->current_tok.loc, SEV_error,
                        "mais de uma cláusula padrão no escolha");
            parse_advance_tok(p); // consome 'padrão'
            break;
        case TOK_open_curly:
            // Isso é um erro, e possivelmente aconteceu por conta de uma
            // sincronização mais cedo. Um bloco solto pode, apesar disso,
            // ser ainda analisado
            diag_unexpected_tok_var(p->diags, p->current_tok, start, 2);
            ok = false;
            break;
        default:
            if(!p->panic) diag_unexpected_tok_var(p->diags,
                    p->current_tok, start, 2);
            p->panic = true;
            return false;
    }
    ExprData cond_dat;
    Expr *cond = parse_optexpr(p, &cond_dat);
    if(cond != NULL) {
        if(padrao) diag_message(p->diags, cond_dat.loc, SEV_error,
                "condição na cláusula padrão");
        if(!tipo_contains(data->t, cond_dat.tipo))
            diag_unexpected_type(p->diags, cond_dat, data->t);
        else if(data->const_conds && !cond_dat.is_const)
            diag_message(p->diags, cond_dat.loc, SEV_error,
                    "esperava uma expressão constante");
    } else {
        if(!padrao && ok) diag_unexpected_tok_msg(p->diags,
                p->current_tok, "uma expressão");
        escolha_sync(p); // caso um erro tenha ocorrido
    }

    Stmt *body = (p->current_tok.tipo == TOK_open_curly) ?
        parse_block(p) : NULL;
    if(padrao) data->padrao = body;
    else ptr_vec_push(data->casos, stmt_caso_new(&p->ast, cond, body));
    return true;
}

// Conteúdos do bloco de escolha
static void *escolha_contents(ParseState *p, void *data_) {
    EscolhaUserdata *data = data_;
    escolha_sync(p); // saímos do modo de pânico
    while(p->current_tok.tipo != TOK_close_curly
            && p->current_tok.tipo != TOK_end) {
        if(!escolha_caso(p, data)) {
            escolha_sync(p);
            continue;
        }
        escolha_sync(p);
    }
    return data->casos;
}

// -----------------------------------------------------------------------------

Stmt *parse_escolha(ParseState *p) {
    parse_advance_tok(p); // consome 'escolha'
    // O lvalue sendo escolhido poder omitido. Isso transforma a estrutura de
    // escolha em uma sintaxe alternativa para uma cadeia de se-senão,
    // eliminando a exigência de que as condições sejam constantes
    Lval *lval = NULL;
    bool const_conds = false;
    Tipo t = tipo_simples_new(TIPO_logico);
    if(p->current_tok.tipo != TOK_open_curly) {
        ExprData lval_dat;
        lval = parse_lval(p, &lval_dat);
        t = lval_dat.tipo;
        const_conds = true;
    }
    EscolhaUserdata u = {
        .t = t, .const_conds = const_conds,
        .casos = ast_vec_new(&p->ast),
        .padrao = NULL
    };
    PtrVec *casos = parse_delims(p,
            TOK_open_curly, TOK_close_curly,
            escolha_contents, &u, NULL,
            "chave aberta não foi fechada");
    return stmt_escolha_new(&p->ast, lval, casos, u.padrao);
}
