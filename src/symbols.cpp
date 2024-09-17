#include <cassert>
#include "symbols.h"
#include "str.h"

NameSpace::NameSpace() : depth_(0), next_(0) {
    // O espaço de identificação surge já com um escopo inicial vazio.
    // Não há nenhum símbolo e a profundidade é 0 por definição
    scopes_.push_back({});
}

// Inicia um novo escopo
void NameSpace::init_scope() {
    scopes_.push_back({});
    depth_ += 1;
}

// Descarta o escopo atual
void NameSpace::del_scope() {
    assert(depth_ > 0 && "[!?] Não é possível remover o escopo global");
    scopes_.pop_back();
    depth_ -= 1;
}

// Resolve um nome, associando-o ao símbolo correspondente
SymbolId NameSpace::resolve(StringId name) const {
    // Algoritmo clássico que percorre a pilha do topo ao fundo
    for(auto scope = scopes_.crbegin(); scope != scopes_.crend(); ++scope) {
        auto p = scope->find(name);
        // Se o nome for encontrado, retorna-se o ID de símbolo
        if(p != scope->end()) return p->second;
    }
    return BAD_SYMBOL; // nome não definido no namespace
}

// Resolve um nome considerando apenas o escopo atual (local)
SymbolId NameSpace::resolve_local(StringId name) const {
    auto top = scopes_.back();
    auto p = top.find(name);
    // Se o nome for encontrado, retorna-se seu ID de símbolo
    if(p != top.end()) return p->second;
    return BAD_SYMBOL;
}

// Adiciona um nome ao escopo atual, retornando seu ID de símbolo
SymbolId NameSpace::declare_name(StringId name) {
    assert(!scopes_.back().contains(name)
            && "[!?] Nome já existe no escopo atual");
    scopes_.back()[name] = next_;
    return next_++;
}
