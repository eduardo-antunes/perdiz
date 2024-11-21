#include "tipos.h"

#include <string>
#include <memory>
#include <sstream>
#include <cassert>
using std::string;
using std::ostringstream;
using std::make_unique;
using std::unique_ptr;

Ty_repo::Ty_repo() {
    // Os tipos primitivos são inseridos na forma de tipos simples com índices
    // numéricos idênticos aos valores de suas constantes correspondentes. Isso
    // permite integrar a nova arquitetura de tipos com os processos antigos de
    // verificação de forma indolor
    for(Tipo_primitivo t = TIPO_INTEIRO; t < NUM_TIPOS; t = (Tipo_primitivo)(1 + t)) {
        Ty ty = get(make_unique<Tipo_simples>(t));
        assert(ty == t);
    }
}

// "Stringificação" de tipos simples
string Tipo_simples::str() const {
    return (t == TIPO_INVALIDO) ? "<invalido>" : tipo_primitivo_text[t];
}

// "Stringificação" legível de tipos simples
string Tipo_simples::show(bool plural) const {
    ostringstream os;
    os << str() << (plural ? "s" : "");
    return os.str();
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

// "Stringificação" legível de tipos vetoriais
string Tipo_vetor::show(bool plural) const {
    ostringstream os;
    os << "vetor" << (plural ? "es" : "") << " de " << tipo->show(true)
        << " com " << length << " posições";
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
    std::shared_ptr<Tipo> t = std::move(tipo);
    // Checa se o tipo já foi internalizado
    auto entry = ids_.find(t);
    if(entry != ids_.end())
        return entry->second;

    // Realiza a internalização em si
    int n = tipos_.size();
    tipos_.push_back(t);
    ids_[t] = n;
    return n;
}

// Fornece um ID para um tipo vetorial
Ty Ty_repo::get_vec(int len, Ty tipo) {
    // Sim, isso viola a propriedade de unicidade do ponteiro
    // Sim, eu sei que isso é ruim. Prometo que vou pensar em uma maneira melhor
    // em um futuro muito próximo
    auto t = tipos_[tipo];
    auto vec_t = make_unique<Tipo_vetor>(len, t);
    return get(std::move(vec_t));
}

// Fornece a representação textual do tipo
std::string Ty_repo::show(Ty ty) const {
    return (ty < 0) ? "<inválido>" : tipos_[ty]->show();
}
