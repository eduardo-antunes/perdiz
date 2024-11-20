#include "tipos.h"

#include <string>
#include <sstream>
#include <cassert>
using std::string;
using std::ostringstream;

// "Stringificação" de tipos simples
string Tipo_simples::str() const {
    return tipo_primitivo_text[t];
}

// Igualdade entre tipos simples
bool Tipo_simples::operator==(const Tipo &other) const {
    // Usando typeid para verificar o tipo (RTTI precisa estar ligado)
    if(typeid(*this) != typeid(other)) return false;

    // Simples comparação direta entre os inteiros que denotam os tipos
    // primitivos da linguagem
    auto t1 = static_cast<const Tipo_simples&>(other);
    return this->t == t1.t;
}

// "Stringificação" de tipos vetoriais
string Tipo_vetor::str() const {
    ostringstream os;
    os << "[" << length << "]" << tipo->str();
    return os.str();
}

// Igualdade entre tipos vetoriais
bool Tipo_vetor::operator==(const Tipo &outro) const {
    // Usando typeid para verificar o tipo (RTTI precisa estar ligado)
    if(typeid(*this) != typeid(outro)) return false;

    // Tipos vetoriais são iguais se são de igual tamanho e os tipos de seus
    // conteúdos também são idênticos
    if(this->length != static_cast<const Tipo_vetor&>(outro).length) return false;
    return *this->tipo == *static_cast<const Tipo_vetor&>(outro).tipo;
}

// Fornece um ID para o tipo dado
Ty Ty_repo::get(std::unique_ptr<Tipo> tipo) {
    // Checa se o tipo já foi internalizado
    auto entry = ids_.find(tipo);
    if(entry != ids_.end())
        return entry->second;

    // Realiza a internalização em si
    int n = tipos_.size();
    tipos_.push_back(&*tipo);
    ids_[std::move(tipo)] = n;
    return n;
}

// Fornece a representação textual do tipo
std::string Ty_repo::show(Ty ty) {
    assert(ty >= 0 && "[?] Nada de índices de tipo negativos!");
    return tipos_[ty]->str();
}
