#include "tokens.h"

// Representações textuais dos tipos de tokens, para fins de mensagens de erro
const char *token_text [ NUM_TOKENS ] = {
    [ TOK_end     ] = "fim do código" ,
    [ TOK_inteiro ] = "inteiro"       ,
    [ TOK_real    ] = "número real"   ,
    [ TOK_logico  ] = "valor lógico"  ,
    [ TOK_texto   ] = "texto"         ,
    [ TOK_carac   ] = "caractere"     ,
    [ TOK_ident   ] = "identificador" ,
    [ TOK_const   ] = "constante"     ,

    [ TOK_open_paren   ] = "("  ,
    [ TOK_close_paren  ] = ")"  ,
    [ TOK_open_square  ] = "["  ,
    [ TOK_close_square ] = "]"  ,
    [ TOK_open_curly   ] = "{"  ,
    [ TOK_close_curly  ] = "}"  ,
    [ TOK_ampersand    ] = "&"  ,
    [ TOK_semi         ] = ";"  ,
    [ TOK_left_arrow   ] = "<-" ,
    [ TOK_right_arrow  ] = "->" ,
    [ TOK_comma        ] = ","  ,
    [ TOK_dot          ] = "."  ,
    [ TOK_colon        ] = ":"  ,

    [ TOK_plus       ] = "+"   ,
    [ TOK_minus      ] = "-"   ,
    [ TOK_star       ] = "*"   ,
    [ TOK_caret      ] = "^"   ,
    [ TOK_slash      ] = "/"   ,
    [ TOK_dslash     ] = "//"  ,
    [ TOK_percent    ] = "%"   ,
    [ TOK_less       ] = "<"   ,
    [ TOK_greater    ] = ">"   ,
    [ TOK_equal      ] = "="   ,
    [ TOK_less_eq    ] = "<="  ,
    [ TOK_greater_eq ] = ">="  ,
    [ TOK_equal_eq   ] = "=="  ,
    [ TOK_bang_eq    ] = "!="  ,
    [ TOK_conj       ] = "e"   ,
    [ TOK_neg        ] = "não" ,
    [ TOK_disj       ] = "ou"  ,

    [ TOK_se        ] = "se"        ,
    [ TOK_seja      ] = "seja"      ,
    [ TOK_senao     ] = "senão"     ,
    [ TOK_escolha   ] = "escolha"   ,
    [ TOK_caso      ] = "caso"      ,
    [ TOK_padrao    ] = "padrão"    ,
    [ TOK_enquanto  ] = "enquanto"  ,
    [ TOK_estrutura ] = "estrutura" ,
    [ TOK_para      ] = "para"      ,
    [ TOK_cada      ] = "cada"      ,
    [ TOK_de        ] = "de"        ,
    [ TOK_ate       ] = "até"       ,
    [ TOK_passo     ] = "passo"     ,
    [ TOK_chega     ] = "chega"     ,
    [ TOK_proximo   ] = "próximo"   ,
    [ TOK_retorne   ] = "retorne"   ,
    [ TOK_funcao    ] = "função"    ,

    // Não são de fato usados em mensagens
    [ TOK_tipo_inteiro ] = "tipo inteiro"   ,
    [ TOK_tipo_real    ] = "tipo real"      ,
    [ TOK_tipo_logico  ] = "tipo logico"    ,
    [ TOK_tipo_texto   ] = "tipo texto"     ,
    [ TOK_tipo_carac   ] = "tipo caractere" ,
    [ TOK_erro         ] = "<erro>"         ,
};

// Representações textuais dos tipos de tokens, para fins de depuração
const char *token_debug_text [ NUM_TOKENS ] = {
    [ TOK_end     ] = "end"     ,
    [ TOK_inteiro ] = "inteiro" ,
    [ TOK_real    ] = "real"    ,
    [ TOK_logico  ] = "logico"  ,
    [ TOK_texto   ] = "texto"   ,
    [ TOK_carac   ] = "carac"   ,
    [ TOK_ident   ] = "ident"   ,
    [ TOK_const   ] = "const"   ,

    [ TOK_open_paren   ] = "open_paren"   ,
    [ TOK_close_paren  ] = "close_paren"  ,
    [ TOK_open_square  ] = "open_square"  ,
    [ TOK_close_square ] = "close_square" ,
    [ TOK_open_curly   ] = "open_curly"   ,
    [ TOK_close_curly  ] = "close_curly"  ,
    [ TOK_ampersand    ] = "ampersand"    ,
    [ TOK_left_arrow   ] = "left_arrow"   ,
    [ TOK_right_arrow  ] = "right_arrow"  ,
    [ TOK_semi         ] = "semi"         ,
    [ TOK_comma        ] = "comma"        ,
    [ TOK_dot          ] = "dot"          ,
    [ TOK_colon        ] = "colon"        ,

    [ TOK_plus       ] = "plus"       ,
    [ TOK_minus      ] = "minus"      ,
    [ TOK_star       ] = "star"       ,
    [ TOK_caret      ] = "caret"      ,
    [ TOK_slash      ] = "slash"      ,
    [ TOK_dslash     ] = "dslash"     ,
    [ TOK_percent    ] = "percent"    ,
    [ TOK_less       ] = "less"       ,
    [ TOK_greater    ] = "greater"    ,
    [ TOK_equal      ] = "equal"      ,
    [ TOK_less_eq    ] = "less_eq"    ,
    [ TOK_greater_eq ] = "greater_eq" ,
    [ TOK_equal_eq   ] = "equal_eq"   ,
    [ TOK_bang_eq    ] = "bang_eq"    ,
    [ TOK_conj       ] = "conj"       ,
    [ TOK_neg        ] = "neg"        ,
    [ TOK_disj       ] = "disj"       ,

    [ TOK_se        ] = "se"        ,
    [ TOK_seja      ] = "seja"      ,
    [ TOK_senao     ] = "senao"     ,
    [ TOK_escolha   ] = "escolha"   ,
    [ TOK_caso      ] = "caso"      ,
    [ TOK_padrao    ] = "padrao"    ,
    [ TOK_enquanto  ] = "enquanto"  ,
    [ TOK_estrutura ] = "estrutura" ,
    [ TOK_para      ] = "para"      ,
    [ TOK_cada      ] = "cada"      ,
    [ TOK_de        ] = "de"        ,
    [ TOK_ate       ] = "ate"       ,
    [ TOK_passo     ] = "passo"     ,
    [ TOK_chega     ] = "chega"     ,
    [ TOK_proximo   ] = "proximo"   ,
    [ TOK_retorne   ] = "retorne"   ,
    [ TOK_funcao    ] = "funcao"    ,

    [ TOK_tipo_inteiro ] = "tipo_inteiro" ,
    [ TOK_tipo_real    ] = "tipo_real"    ,
    [ TOK_tipo_logico  ] = "tipo_logico"  ,
    [ TOK_tipo_texto   ] = "tipo_texto"   ,
    [ TOK_tipo_carac   ] = "tipo_carac"   ,
    [ TOK_erro         ] = "<erro>"       ,
};

// -----------------------------------------------------------------------------

#include <stdio.h>
#include <inttypes.h>

#include "scanner.h"
#include "diag/vec.h"

void tokenize(const char *source, const char *filename) {
    DiagVec diags;
    diag_vec_init(&diags);
    StringRepo strings;
    string_repo_init(&strings);

    ScanState scan;
    scan_init(&scan, &strings, &diags);
    scan_set_source(&scan, source);

    StringView sv;
    bool first = true;
    size_t prev_line = 0;
    while(true) {
        Token tok = scan_get_token(&scan);
        if(tok.tipo == TOK_end) break;

        Loc loc = tok.loc;
        if(loc.line > prev_line) {
            prev_line = loc.line;
            if(!first) printf("\n");
            else first = false;
            printf("--> Na linha %zu:\n", loc.line);
        }
        printf("  %02zu - %02zu: %s ", loc.col, loc.visual_length,
                token_debug_text[tok.tipo]);
        switch(tok.tipo) {
            case TOK_inteiro:
                printf(" %" PRId64, tok.as.inteiro);
                break;
            case TOK_real:
                printf(" %g", tok.as.real);
                break;
            case TOK_texto:
                if(tok.as.texto.text == NULL) printf(" <string-nula>");
                else printf("\"" SV_FMT "\"", SV_ARG(tok.as.texto));
                break;
            default:
                sv = scan_get_text(&scan);
                printf("'" SV_FMT "'", SV_ARG(sv));
                break;
        }
        printf("\n");
    }
    // diag_vec_print(&diags);
    diag_vec_free(&diags);
    string_repo_free(&strings);
}
