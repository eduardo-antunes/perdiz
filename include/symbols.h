#ifndef RASCUNHO_SYMBOLS_H
#define RASCUNHO_SYMBOLS_H

// Símbolos é um termo genérico que se refere às variáveis, constantes e funções
// em um programa. Dentro do compilador, cada símbolo possui um identificador
// numérico único. A tabela de símbolos associa tais identificadores aos
// metadados de cada símbolo: nome, tipo, etc.

#include "str.h"
#include "tipos.h"

#include <vector>
#include <unordered_map>

// Identificador numérico único de cada símbolo
using Symbol_id = int;

// Constante que indica um símbolo inválido ou ausente
constexpr Symbol_id NO_SYMBOL = static_cast<Symbol_id>(-1);


// Tabela de símbolos. Contém dados relativos a todos os símbolos do programa
class Sym_table {
public:
    // Fornece o tipo de um símbolo
    Tipo get_tipo(Symbol_id sym) { return symbols_[sym].tipo; }

    // Adiciona um novo símbolo à tabela
    void add(Str name, Tipo tipo) { symbols_.push_back({ name, tipo }); }

    // Impressão legível da tabela
    void print_table(String_repo &strings) const;

private:
    // Metadados de cada símbolo na tabela
    struct Sym_data {
        Str name;
        Tipo tipo;
    };

    std::vector<Sym_data> symbols_;
};

// Imprime a tabela de símbolos de maneira legível
void table_print(const Sym_table &table, const String_repo &names);

// O espaço de identificação (namespace) representa todas as associações entre
// nomes e símbolos presentes no programa em um dado ponto. Ele consiste em uma
// pilha de escopos, cada um com um conjunto independente de tais associações.
// Ao resolver um nome, a associção mais próxima do topo da pilha é a que vale,
// de acordo com as regras do escopo léxico. NOTE que os nomes são representados
// por instâncias de StringId, i.e. strings internalizadas.

class Namespace {
public:
    Namespace();
    void init_scope(); // inicia um novo escopo
    void del_scope();  // descarta o escopo atual

    // Resolve um nome, associando-o ao símbolo correspondente
    Symbol_id resolve(Str name) const;

    // Resolve um nome considerando apenas o escopo atual (local)
    Symbol_id resolve_local(Str name) const;

    // Adiciona um nome ao escopo atual, retornando seu ID de símbolo
    Symbol_id declare_name(Str name);

private:
    int depth_;     // profundidade de aninhamento atual
    Symbol_id next_; // ID do próximo símbolo

    // Pilha de tabelas hash, representa os escopos, associando nomes a símbolos
    std::vector<std::unordered_map<Str, Symbol_id>> scopes_;
};

#endif // RASCUNHO_SYMBOLS_H
