#include "memory.h"
#include "ast/stmt.h"

// Definição do alocador estilo arena ------------------------------------------

typedef struct stmt_region {
    struct stmt_region *next;
    size_t count, capacity;
    Stmt contents[];
} StmtRegion;

static StmtRegion *stmt_region_new(size_t capacity) {
    StmtRegion *r = reallocate(NULL, 1, sizeof(StmtRegion)
            + capacity * sizeof(Stmt));
    r->next = NULL;
    r->count = 0;
    r->capacity = capacity;
    return r;
}

static void stmt_region_free(StmtRegion *r) {
    free_mem(r);
}

// -----------------------------------------------------------------------------

void stmt_arena_init(StmtArena *a) {
    a->first = a->last = NULL;
    a->total_capacity = 0;
}

void stmt_arena_free(StmtArena *a) {
    StmtRegion *ptr = a->first, *aux;
    while(ptr != NULL) {
        aux = ptr->next;
        stmt_region_free(ptr);
        ptr = aux;
    }
    stmt_arena_init(a);
}

#define STMT_INITIAL_CAP   32
#define STMT_GROWTH_FACTOR 2

Stmt *stmt_arena_new(StmtArena *a, TipoStmt tipo) {
    // Verificamos se há memória suficiente para a nova alocação. Caso não
    // haja, alocamos uma nova região ao final da lista encadeada
    if(a->last == NULL || a->last->count + 1 > a->last->capacity) {
        size_t new_cap = (a->total_capacity == 0) ? STMT_INITIAL_CAP
            : (STMT_GROWTH_FACTOR - 1) * a->total_capacity;
        StmtRegion *r = stmt_region_new(new_cap);

        if(a->last != NULL) {
            a->last->next = r;
            a->last = r;
        } else a->first = a->last = r;
        a->total_capacity += new_cap;
    }
    // Alocamos a nova instrução no final da última região
    Stmt *s = &a->last->contents[a->last->count++];
    s->tipo = tipo;
    return s;
}

#undef STMT_INITIAL_CAP
#undef STMT_GROWTH_FACTOR

// Funções de inicialização ----------------------------------------------------

Stmt *stmt_block_new(StmtArena *a, GenericVec *statements) {
    Stmt *s = stmt_arena_new(a, STMT_block);
    s->as.block = statements;
    return s;
}

Stmt *stmt_seja_new(StmtArena *a, SymbolId sym, Expr *init_expr) {
    Stmt *s = stmt_arena_new(a, STMT_seja);
    s->as.seja.sym = sym;
    s->as.seja.expr = init_expr;
    return s;
}

Stmt *stmt_atrib_new(StmtArena *a, Lval *lval, Expr *expr) {
    Stmt *s = stmt_arena_new(a, STMT_atrib);
    s->as.atrib.lval = lval;
    s->as.atrib.expr = expr;
    return s;
}

Stmt *stmt_se_new(StmtArena *a, Expr *condition, Stmt *then_do,
    Stmt *else_do) {
    Stmt *s = stmt_arena_new(a, STMT_se);
    s->as.se.condition = condition;
    s->as.se.then_do = then_do;
    s->as.se.else_do = else_do;
    return s;
}

Stmt *stmt_caso_new(StmtArena *a, Expr *condition, Stmt *then_do) {
    Stmt *s = stmt_arena_new(a, STMT_caso);
    s->as.caso.condition = condition;
    s->as.caso.then_do = then_do;
    return s;
}

Stmt *stmt_escolha_new(StmtArena *a, Lval *controle, GenericVec *casos) {
    Stmt *s = stmt_arena_new(a, STMT_escolha);
    s->as.escolha.controle = controle;
    s->as.escolha.casos = casos;
    return s;
}

Stmt *stmt_enquanto_new(StmtArena *a, Expr *condition, Stmt *body) {
    Stmt *s = stmt_arena_new(a, STMT_enquanto);
    s->as.enquanto.condition = condition;
    s->as.enquanto.body = body;
    return s;
}

Stmt *stmt_chega_new(StmtArena *a) {
    return stmt_arena_new(a, STMT_chega);
}

Stmt *stmt_proximo_new(StmtArena *a) {
    return stmt_arena_new(a, STMT_proximo);
}

Stmt *stmt_para_new(StmtArena *a, SymbolId controle, Expr *init,
        Expr *condition, Stmt *post, Stmt *body) {
    Stmt *s = stmt_arena_new(a, STMT_para);
    s->as.para.controle = controle;
    s->as.para.init = init;
    s->as.para.condition = condition;
    s->as.para.post = post;
    s->as.para.body = body;
    return s;
}

Stmt *stmt_para_pascal_new(StmtArena *a, SymbolId controle, Expr *start,
        Expr *end, Expr *passo, Stmt *body) {
    Stmt *s = stmt_arena_new(a, STMT_para_pascal);
    s->as.para_pascal.controle = controle;
    s->as.para_pascal.start = start;
    s->as.para_pascal.end = end;
    s->as.para_pascal.passo = passo;
    s->as.para_pascal.body = body;
    return s;
}

Stmt *stmt_para_cada_new(StmtArena *a, SymbolId iter_sym, Expr *collection,
        Stmt *body) {
    Stmt *s = stmt_arena_new(a, STMT_para_cada);
    s->as.para_cada.iter_sym = iter_sym;
    s->as.para_cada.collection = collection;
    s->as.para_cada.body = body;
    return s;
}

Stmt *stmt_func_decl_new(StmtArena *a, SymbolId sym, Stmt *body) {
    Stmt *s = stmt_arena_new(a, STMT_func_decl);
    s->as.func_decl.sym = sym;
    s->as.func_decl.body = body;
    return s;
}
