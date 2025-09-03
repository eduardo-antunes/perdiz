#include "sym.h"
#include "diag.h"
#include "sem_check.h"
#include "def/prog_desc.h"

// Checa se todas as funções declaradas estão implementadas
static void check_func_impl(const SymTable *st, DiagVec *diags) {
    for(int i = 0; i < st->functions.count; ++i) {
        FuncData *f = func_vec_get(&st->functions, i);
        if(!f->impl) diag_message_s(diags, f->loc, SEV_error,
                "função não foi implementada",
                "Adicione um corpo a alguma de suas declarações");
    }
}

void sem_check_all(const ProgramDesc *prog, DiagVec *diags) {
    check_func_impl(&prog->syms, diags);
}
