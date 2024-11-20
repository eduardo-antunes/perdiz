#include <cassert>
#include <fmt/core.h>

#include "str.h"
#include "symbols.h"
#include "tipos.h"

// Fornece o tipo de um símbolo
Ty Sym_table::get_tipo(Symbol_id sym) const {
    if(sym == NO_SYMBOL) return TIPO_INVALIDO;
    assert(sym >= 0 && sym < (Symbol_id) symbols_.size() && "[?] Símbolo inválido");
    return symbols_[sym].tipo;
}

// Adiciona um novo símbolo
void Sym_table::add(Symbol_id sym, Str name, Ty tipo) {
    // Um símbolo deve ser sempre sucessor do anterior
    assert(sym == (Symbol_id) symbols_.size() && "[?] Símbolo não consecutivo");
    symbols_.push_back({ name, tipo });
}

// Imprime a tabela de símbolos de maneira legível
void Sym_table::print(String_repo &strings, Ty_repo &tipos) const {
    decltype(symbols_.size()) sym;
    for(sym = 0; sym < symbols_.size(); ++sym) {
        auto name = strings.show(symbols_[sym].name);
        auto t = symbols_[sym].tipo;
        auto tipo = tipos.show(t);
        fmt::print("{:2d}: {:11s} | {}\n", sym, name, tipo);
    }
}

Namespace::Namespace(): depth_(0), next_(0) {
    // O espaço de identificação surge já com um escopo inicial vazio.
    // Não há nenhum símbolo e a profundidade é 0 por definição
    scopes_.push_back({});
}

// Inicia um novo escopo
void Namespace::init_scope() {
    scopes_.push_back({});
    depth_ += 1;
}

// Descarta o escopo atual
void Namespace::del_scope() {
    assert(depth_ > 0 && "[!?] Não é possível remover o escopo global");
    scopes_.pop_back();
    depth_ -= 1;
}

// Resolve um nome, associando-o ao símbolo correspondente
Symbol_id Namespace::resolve(Str name) const {
    // Algoritmo clássico que percorre a pilha do topo ao fundo
    for(auto scope = scopes_.crbegin(); scope != scopes_.crend(); ++scope) {
        auto p = scope->find(name);
        // Se o nome for encontrado, retorna-se o ID de símbolo
        if(p != scope->end()) return p->second;
    }
    return NO_SYMBOL; // nome não definido no namespace
}

// Resolve um nome considerando apenas o escopo atual (local)
Symbol_id Namespace::resolve_local(Str name) const {
    auto top = scopes_.back();
    auto p = top.find(name);
    // Se o nome for encontrado, retorna-se seu ID de símbolo
    if(p != top.end()) return p->second;
    return NO_SYMBOL;
}

// Adiciona um nome ao escopo atual, retornando seu ID de símbolo
Symbol_id Namespace::declare_name(Str name) {
    assert(!scopes_.back().contains(name)
            && "[!?] Nome já existe no escopo atual");
    scopes_.back()[name] = next_;
    return next_++;
}
