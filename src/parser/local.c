#include "ast.h"
#include "diag.h"
#include "parser.h"
#include "def/attr.h"

#include "sym/env.h"
#include "ast/stmt.h"

#include "def/tokens.h"
#include "utils/ptr_vec.h"

// Uma nota sobre atributos sintetizados: o atributo returns de um bloco deve
// ser igual ao returns de sua última instrução. Na definição abaixo, como
// dada instrução sobreescreve esse atributo, o valor que fica é precisamente
// o da última, como queríamos.

// Processa uma instrução de um bloco local
static Stmt *local_stmt(ParseState *p, bool *retorne, StmtData *data) {
    if(*retorne)
        diag_message_s(p->diags, p->current_tok.loc, SEV_error,
                "instruções após um retorno não são permitidas",
                "Mesmo que fossem, não teriam nenhum efeito");
    Stmt *stmt;
    switch(p->current_tok.tipo) {
        case TOK_seja       : stmt = parse_seja(p, false, data); break;
        case TOK_ident      : stmt = parse_atrib_func(p, data);  break;
        case TOK_const      : stmt = parse_atrib_func(p, data);  break;
        case TOK_se         : stmt = parse_se_senao(p, data);    break;
        case TOK_escolha    : stmt = parse_escolha(p, data);     break;
        case TOK_enquanto   : stmt = parse_enquanto(p, data);    break;
        case TOK_para       : stmt = parse_para(p, data);        break;
        case TOK_open_curly : stmt = parse_block(p, data);       break;
        case TOK_pare       : stmt = parse_pare(p, data);        break;
        case TOK_continue   : stmt = parse_continue(p, data);    break;
        case TOK_retorne:
            *retorne = true;
            stmt = parse_retorne(p, data);
            break;
        default:
            if(!p->panic) diag_unexpected_tok_msg(p->diags,
                    p->current_tok, "uma instrução qualquer");
            p->panic = true;
            return NULL;
    }
    while(p->current_tok.tipo == TOK_semi) parse_advance_tok(p);
    return stmt;
}

// Sincronização em blocos locais
static void local_sync(ParseState *p) {
    while(p->panic) {
        switch(p->current_tok.tipo) {
            case TOK_open_curly:
            case TOK_close_curly:
            case TOK_seja:
            case TOK_se:
            case TOK_escolha:
            case TOK_enquanto:
            case TOK_para:
            case TOK_end:
                p->panic = false;
                break;
            default:
                parse_advance_tok(p);
        }
    }
}

// Processa os conteúdos de um bloco local
void *local_contents(ParseState *p, void *data_) {
    StmtData *data = data_;
    bool retorne = false;
    PtrVec *statements = ast_vec_new(&p->ast);
    while(p->current_tok.tipo != TOK_close_curly
            && p->current_tok.tipo != TOK_end) {
        Stmt *stmt = local_stmt(p, &retorne, data);
        if(stmt == NULL) {
            local_sync(p);
            continue;
        }
        ptr_vec_push(statements, stmt);
        local_sync(p);
    }
    return stmt_block_new(&p->ast, statements);
}

// -----------------------------------------------------------------------------

Stmt *parse_block_noscope(ParseState *p, StmtData *data) {
    local_sync(p); // saímos do modo de pânico
    return parse_delims(p,
            TOK_open_curly, TOK_close_curly,
            local_contents, data, NULL,
            "chave aberta não foi fechada");
}

Stmt *parse_block(ParseState *p, StmtData *data) {
    env_enter_new_scope(&p->env);
    Stmt *block = parse_block_noscope(p, data);
    env_exit_current_scope(&p->env);
    return block;
}
