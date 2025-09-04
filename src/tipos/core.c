/*
Esse arquivo é parte do compilador da linguagem perdiz.
Copyright (C) 2025  Eduardo Antunes S. Vieira <eduardoantunes986@gmail.com>

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include <stdio.h>
#include <stdbool.h>

#include "tipos.h"
#include "tipos/fields.h"
#include "string/view.h"
#include "string/repo.h"

bool tipo_num(Tipo tipo) {
    if(tipo.cat != CAT_simples) return false;
    return tipo.as.simples == TIPO_inteiro
        || tipo.as.simples == TIPO_real
        || tipo.as.simples == TIPO_invalido
        || tipo.as.simples == TIPO_qualquer;
}

bool tipo_inval(Tipo tipo) {
    if(tipo.cat != CAT_simples) return false;
    return tipo.as.simples == TIPO_invalido;
}

bool tipo_vetor(Tipo tipo) {
    if(tipo_inval(tipo)) return true;
    return tipo.cat == CAT_vetor
        || tipo.cat == CAT_vs;
}

bool tipo_estrut(Tipo tipo) {
    if(tipo_inval(tipo)) return true;
    return tipo.cat == CAT_estrut;
}

bool tipo_const(Tipo tipo) {
    if(tipo.cat != CAT_simples) return false;
    TipoSimples t = tipo.as.simples;
    return t != TIPO_texto
        && t != TIPO_vazio;
}

// -----------------------------------------------------------------------------

static bool contains(TipoSimples tipo, TipoSimples sub) {
    if(tipo == TIPO_invalido || tipo == TIPO_qualquer
            || sub == TIPO_invalido) return true;
    if(tipo == TIPO_real && sub == TIPO_inteiro) return true;
    return tipo == sub;
}

static bool vs_inval(Tipo tipo) {
    return tipo.cat == CAT_vs && tipo.as.vs.interno == TIPO_invalido;
}

// O parâmetro extra eq define se igualdade estrita é exigida para os tipos
// internos de vetores. Assim, se eq for verdadeiro, []real não conterá
// []inteiro, o que faz sentido em parâmetros de funções, por exemplo
static bool tipo_contains_ext(Tipo tipo, Tipo sub, bool eq) {
    if(tipo_inval(tipo) || tipo_inval(sub)) return true;
    if(tipo.cat != sub.cat) {
        // Aqui, em geral, o resultado deve ser false, mas a diferenciação entre
        // vetores simples e comuns gera um caso especial: um vetor simples
        // invalido contém e está contido em vetores comuns, desde que o
        // tamanho seja adequado
        if(vs_inval(tipo) && sub.cat == CAT_vetor)
            return tipo.as.vs.tam < 0
                || tipo.as.vs.tam >= sub.as.vetor->tam;
        else if(vs_inval(sub) && tipo.cat == CAT_vetor)
            return tipo.as.vetor->tam < 0
                || tipo.as.vetor->tam >= sub.as.vs.tam;
        return false; // caso mais comum
    }

    switch(tipo.cat) {
    case CAT_simples:
        if(eq) return tipo.as.simples == sub.as.simples;
        return contains(tipo.as.simples, sub.as.simples);

    // Para vetores (simples ou não), as regras são:
    // * Se S for o vetor vazio inválido, T contém S;
    // * O tipo interno de T deve conter o de S;
    // * Se T for dinâmico, T contém S;
    // * Se T for maior que S, T contém S.
    case CAT_vetor:
        if(!tipo_contains_ext(tipo.as.vetor->interno,
                    sub.as.vetor->interno, eq))
            return false;
        if(tipo.as.vetor->tam < 0) return true;
        return tipo.as.vetor->tam >= sub.as.vetor->tam;
    case CAT_vs:
        if(eq && tipo.as.vs.interno != sub.as.vs.interno)
            return false;
        if(!eq && !contains(tipo.as.vs.interno, sub.as.vs.interno))
            return false;
        if(tipo.as.vs.tam < 0) return true;
        return tipo.as.vs.tam >= sub.as.vs.tam;

    // Estruturas devem ter exatamente o mesmo nome. Os campos são
    // irrelevantes nesse ponto - dois tipos X e Y com campos de mesmo
    // nome e tipo são considerados distintos ainda assim
    case CAT_estrut:
        return sv_interned_equals(tipo.as.estrut->name,
                sub.as.estrut->name);
    }
    __builtin_unreachable();
}

bool tipo_contains(Tipo tipo, Tipo sub) {
    if(tipo.cat == CAT_simples)
        return tipo_contains_ext(tipo, sub, false);
    return tipo_contains_ext(tipo, sub, true);
}

bool tipo_contains_init(Tipo tipo, Tipo sub) {
    return tipo_contains_ext(tipo, sub, false);
}

bool tipo_contains_s(TipoSimples tipo, Tipo sub) {
    if(sub.cat != CAT_simples) return false;
    return contains(tipo, sub.as.simples);
}

bool tipo_valid_conv(Tipo a, Tipo b) {
    // Não é possível converter explicitamente tipos não simples, pois há uma
    // variedade considerável de possíveis procedimentos de conversão e não
    // faz sentido escolher nenhum
    if(a.cat != CAT_simples || b.cat != CAT_simples) return false;

    // Para os tipos simples, valem as seguintes regras:
    // * Nenhuma conversão a partir do tipo texto. O usuário deve usar funções
    //   específicas de processamento de texto;
    // * Nenhuma conversão para o tipo lógico. O usuário deve usar operadores de
    //   comparação, pois isso é muito mais claro e óbvio;
    // * Nenhuma conversão do tipo lógico. O usuário deve usar condicionais;
    // * Nenhuma conversão de nem para tipo vazio.
    TipoSimples dst = a.as.simples, src = b.as.simples;
    return src != TIPO_logico
        && src != TIPO_texto
        && src != TIPO_vazio
        && dst != TIPO_logico
        && dst != TIPO_vazio;
}

bool tipo_eq(Tipo tipo, Tipo sub) {
    if(tipo.cat != sub.cat) return false;
    switch(tipo.cat) {
            case CAT_simples:
                return tipo.as.simples == sub.as.simples;
            case CAT_estrut:
                return tipo_contains(tipo, sub);
            case CAT_vs:
                return tipo.as.vs.tam == sub.as.vs.tam
                    && tipo.as.vs.interno == sub.as.vs.interno;
            case CAT_vetor:
                return tipo.as.vetor->tam == sub.as.vetor->tam
                    && tipo_eq(tipo.as.vetor->interno, sub.as.vetor->interno);
    }
    __builtin_unreachable();
}

// -----------------------------------------------------------------------------

Tipo tipo_interno(Tipo t) {
    switch(t.cat) {
    case CAT_simples:
        if(t.as.simples == TIPO_texto)
            return tipo_simples_new(TIPO_carac);
        return TIPO_INVAL;

    case CAT_vetor: return t.as.vetor->interno;
    case CAT_vs: return tipo_simples_new(t.as.vs.interno);
    case CAT_estrut: return TIPO_INVAL;
    }
    __builtin_unreachable();
}

Tipo tipo_interno_efetivo(Tipo tipo, int *depth) {
    switch(tipo.cat) {
    case CAT_vetor:
        if(depth != NULL) *depth = 1;
        break; // continua abaixo
    case CAT_vs:
        if(depth != NULL) *depth = 1;
        return tipo_simples_new(tipo.as.vs.interno);
    default:
        if(depth != NULL) *depth = 0;
        return tipo;
    }
    bool done = false;
    Tipo res = tipo.as.vetor->interno;
    while(!done) {
        switch(res.cat) {
        case CAT_vetor:
            if(depth != NULL) *depth += 1;
            res = res.as.vetor->interno;
            break;
        case CAT_vs:
            if(depth != NULL) *depth += 1;
            res = tipo_simples_new(res.as.vs.interno);
            // fallthrough
        default:
            done = true;
        }
    }
    return res;
}

bool tipo_vetor_dinamico(Tipo tipo) {
    switch(tipo.cat) {
    case CAT_vetor:
        if(tipo.as.vetor->tam < 0) return true;
        return tipo_vetor_dinamico(tipo.as.vetor->interno);
    case CAT_vs:
        return tipo.as.vs.tam < 0;
    default:
        return false;
    }
}

bool tipo_vetor_vazio(Tipo tipo) {
    return tipo_inval(tipo_interno_efetivo(tipo, NULL));
}

int tipo_vetor_tam(Tipo tipo) {
    switch(tipo.cat) {
    case CAT_vetor: return tipo.as.vetor->tam;
    case CAT_vs: return tipo.as.vs.tam;
    default: return -1; // indefinido
    }
}

void tipo_vetor_cpy(Tipo *recv, Tipo src) {
    if(recv->cat != src.cat) {
        // Novamente, há um caso especial revolvendo em torno do vetor inválido
        if(vs_inval(*recv) && src.cat == CAT_vetor) {
            if(src.as.vetor->tam < recv->as.vs.tam)
                src.as.vetor->tam = recv->as.vs.tam;
            *recv = src;
        }
        return;
    }
    switch(recv->cat) {
    case CAT_vetor:
        if(src.as.vetor->tam >= 0)
            recv->as.vetor->tam = src.as.vetor->tam;
        if(tipo_inval(recv->as.vetor->interno)
                && !tipo_inval(src.as.vetor->interno))
            recv->as.vetor->interno = src.as.vetor->interno;
        break;
    case CAT_vs:
        if(src.as.vs.tam >= 0)
            recv->as.vs.tam = src.as.vs.tam;
        if(recv->as.vs.interno == TIPO_invalido
            && src.as.vs.interno != TIPO_invalido)
            recv->as.vs.interno = src.as.vs.interno;
        break;
    default:
        break; // indefinido
    }
}


StringView tipo_estrutura_name(Tipo tipo) {
    if(tipo.cat != CAT_estrut) return sv_init(NULL, 0);
    return tipo.as.estrut->name;
}

Fields *tipo_estrutura_fields(Tipo tipo) {
    if(tipo.cat != CAT_estrut) return NULL;
    return &tipo.as.estrut->fields;
}

// -----------------------------------------------------------------------------

const char *tipo_simples_text [] = {
    [ TIPO_inteiro  ] = "inteiro"    ,
    [ TIPO_real     ] = "real"       ,
    [ TIPO_logico   ] = "lógico"     ,
    [ TIPO_texto    ] = "texto"      ,
    [ TIPO_carac    ] = "caractere"  ,
    [ TIPO_vazio    ] = "vazio"      ,
    [ TIPO_qualquer ] = "simples"    ,
    [ TIPO_invalido ] = "<inválido>" ,
};

void tipo_print(FILE *out, Tipo t) {
    switch(t.cat) {
    case CAT_simples:
        fprintf(out, "%s", tipo_simples_text[t.as.simples]);
        break;
    case CAT_vs:
        if(t.as.vs.tam < 0) fprintf(out, "[]");
        else fprintf(out, "[%d]", t.as.vs.tam);
        fprintf(out, "%s", tipo_simples_text[t.as.vs.interno]);
        break;
    case CAT_vetor:
        if(t.as.vetor->tam < 0) fprintf(out, "[]");
        else fprintf(out, "[%d]", t.as.vetor->tam);
        tipo_print(out, t.as.vetor->interno);
        break;
    case CAT_estrut:
        fprintf(out, "%s", SV_fmt(t.as.estrut->name));
        break;
    }
}

// -----------------------------------------------------------------------------

static void estrut_init(Estrut *e) {
    fields_vec_init(&e->fields);
}

static void estrut_free(Estrut *e) {
    fields_vec_free(&e->fields);
}

#define ARENA_impl
#define ARENA_name      EstruturaArena
#define ARENA_type      Estrut
#define ARENA_elem_init estrut_init
#define ARENA_elem_free estrut_free
#define ARENA_(name)    estrut_arena_##name
#include "data/arena.h"

#define ARENA_impl
#define ARENA_name VetorArena
#define ARENA_type Vetor
#define ARENA_(name) vetor_arena_##name
#include "data/arena.h"

void tipo_arena_init(TipoArena *ar) {
    estrut_arena_init(&ar->estruturas);
    vetor_arena_init(&ar->vetores);
}

void tipo_arena_free(TipoArena *ar) {
    estrut_arena_free(&ar->estruturas);
    vetor_arena_free(&ar->vetores);
}

Tipo tipo_vetor_new(TipoArena *ar, Tipo interno, int tam) {
    Vetor *v = vetor_arena_new(&ar->vetores);
    v->interno = interno;
    v->tam = tam;
    return (Tipo){ .cat = CAT_vetor, .as.vetor = v };
}

Tipo tipo_estrutura_new(TipoArena *ar, StringView name) {
    Estrut *e = estrut_arena_new(&ar->estruturas);
    e->name = name;
    fields_vec_init(&e->fields);
    return (Tipo){ .cat = CAT_estrut, .as.estrut = e };
}
