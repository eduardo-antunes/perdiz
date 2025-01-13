#include "parser.h"
#include "tokens.h"

#include "utils/vec.h"
#include "utils/vec_arena.h"

#include "tipos/core.h"
#include "diagnostics/core.h"
#include "diagnostics/init_utils.h"

#include "ast/lval/core.h"
#include "ast/stmt/init_utils.h"

Stmt *parse_se_senao(ParseState *p) {
    parse_advance_tok(p); // consome 'se'
    ExprData cond_data;
    Expr *cond = parse_expr(p, &cond_data);
    if(cond == NULL) parse_sync_local(p); // recuperação
    else if(!tipo_contains_s(TIPO_logico, cond_data.tipo))
        // Espera-se que a condição seja do tipo lógico
        diag_unexpected_type_sim(p->diagnostics, cond_data, TIPO_logico);

    Stmt *then_do = parse_block_local(p), *else_do = NULL;
    if(p->current_tok.tipo == TOK_senao) {
        parse_advance_tok(p); // consome 'senão'
        else_do = (p->current_tok.tipo == TOK_se) ?
            parse_se_senao(p) : parse_block_local(p);
    }
    return stmt_se_new(&p->statements, cond, then_do, else_do);
}

// -----------------------------------------------------------------------------

// Sincroniza em um bloco de escolha
static void sync_escolha(ParseState *p) {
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

// Processa uma "instrução" de um bloco escolha, i.e. um caso
static Stmt *escolha_statement(ParseState *p, Tipo controle, bool *prev_padrao) {
    bool has_cond = false;
    Loc padrao_loc;
    static TipoToken kw[] = { TOK_caso, TOK_padrao, TOK_open_curly };
    switch(p->current_tok.tipo) {
        case TOK_caso:
            has_cond = true;
            parse_advance_tok(p); // consome 'caso'
            break;
        case TOK_padrao:
            padrao_loc = p->current_tok.loc;
            parse_advance_tok(p); // consome 'padrão'
            break;
        case TOK_open_curly:
            // A palavra-chave 'padrão' pode ser omitida, pois, em termos
            // práticos, ela nada agrega ao significado do código. No entanto,
            // isso não me parece uma boa idea
            padrao_loc = p->current_tok.loc;
            diag_message(p->diagnostics, padrao_loc, SEV_warning,
                    "a palavra-chave 'padrão' foi omitida nessa posição");
            break;
        default:
            if(!p->panic) diag_unexpected_tok_var(p->diagnostics,
                    p->current_tok, kw, 3);
            p->panic = true;
            return NULL;
    }
    Expr *cond = NULL;
    if(has_cond) {
        ExprData cond_dat;
        cond = parse_expr(p, &cond_dat);
        if(cond == NULL) sync_escolha(p); // recuperação
        else if(!tipo_contains(controle, cond_dat.tipo))
            diag_unexpected_type(p->diagnostics, cond_dat, controle);
        else if(!cond_dat.is_const)
            diag_message(p->diagnostics, cond_dat.loc, SEV_error,
                    "esperava uma expressão constante");
    } else {
        if(*prev_padrao)
            // Quando há mais de um caso padrão, apenas o primeiro é
            // considerado. Isso provavelmente não é o que o usuário quer
            diag_message_s(p->diagnostics, padrao_loc, SEV_warning,
                    "já havia um caso padrão nesse escolha antes dessa posição",
                    "Apenas o primeiro caso padrão será considerado");
        *prev_padrao = true;
    }
    Stmt *then_do = (p->current_tok.tipo == TOK_open_curly) ?
        parse_block_local(p) : NULL;
    return stmt_caso_new(&p->statements, cond, then_do);
}

// Processa um bloco de escolha
static GenericVec *block_escolha(ParseState *p, Tipo controle) {
    Loc open_curly;
    bool had_open_curly = false;
    if(p->current_tok.tipo == TOK_open_curly) {
        had_open_curly = true;
        open_curly = p->current_tok.loc;
        parse_advance_tok(p); // consome '{'
    } else {
        if(!p->panic) diag_unexpected_tok(p->diagnostics, p->current_tok,
                TOK_open_curly);
        p->panic = true;
    }
    // Processamos a lista de casos até que o bloco feche
    bool prev_padrao = false;
    GenericVec *casos = vec_arena_new(&p->vecs);
    while(p->current_tok.tipo != TOK_end
            && p->current_tok.tipo != TOK_close_curly) {
        Stmt *caso = escolha_statement(p, controle, &prev_padrao);
        if(caso == NULL) {
            sync_escolha(p);
            continue;
        }
        generic_vec_push(casos, caso);
        sync_escolha(p);
    }
    if(p->current_tok.tipo != TOK_close_curly) {
        if(!p->panic) {
            if(had_open_curly) diag_message(p->diagnostics, open_curly,
                    SEV_error, "chave aberta não foi fechada");
            else diag_unexpected_tok(p->diagnostics, p->current_tok,
                    TOK_close_curly);
        }
        p->panic = true;
    } else parse_advance_tok(p); // consome '}'
    return casos;
}

Stmt *parse_escolha(ParseState *p) {
    parse_advance_tok(p); // consome 'escolha'
    ExprData controle_dat;
    Lval *controle = parse_lvalue(p, &controle_dat);
    if(controle == NULL) {
        sync_escolha(p); // recuperação
        controle_dat.tipo = TIPO_INVAL;
    }
    GenericVec *casos = block_escolha(p, controle_dat.tipo);
    return stmt_escolha_new(&p->statements, controle, casos);
}
