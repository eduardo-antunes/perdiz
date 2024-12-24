#include "ast/expr/operators.h"

const char *unop_text[NUM_UNOP] = {
    [ UNOP_mais    ] = "mais"    ,
    [ UNOP_menos   ] = "menos"   ,
    [ UNOP_negacao ] = "negação" ,
};

const char *binop_text[NUM_BINOP] = {
    [ BINOP_sum        ] = "soma"            ,
    [ BINOP_sub        ] = "subtração"       ,
    [ BINOP_mul        ] = "produto"         ,
    [ BINOP_div        ] = "divisão"         ,
    [ BINOP_idiv       ] = "divisão-inteira" ,
    [ BINOP_less       ] = "menor-que"       ,
    [ BINOP_less_eq    ] = "menor-igual"     ,
    [ BINOP_greater    ] = "maior-que"       ,
    [ BINOP_greater_eq ] = "maior-igual"     ,
    [ BINOP_eq         ] = "igual"           ,
    [ BINOP_ne         ] = "diferente"       ,
    [ BINOP_disj       ] = "disjunção"       ,
    [ BINOP_conj       ] = "conjunção"       ,
};

BinClass binop_class [NUM_BINOP] = {
    [ BINOP_sum        ] = BIN_numeric,
    [ BINOP_sub        ] = BIN_numeric,
    [ BINOP_mul        ] = BIN_numeric,
    [ BINOP_div        ] = BIN_div,
    [ BINOP_idiv       ] = BIN_idiv,
    [ BINOP_less       ] = BIN_relational,
    [ BINOP_less_eq    ] = BIN_relational,
    [ BINOP_greater    ] = BIN_relational,
    [ BINOP_greater_eq ] = BIN_relational,
    [ BINOP_eq         ] = BIN_eq,
    [ BINOP_ne         ] = BIN_eq,
    [ BINOP_disj       ] = BIN_log,
    [ BINOP_conj       ] = BIN_log,
};
