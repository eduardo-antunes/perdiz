#ifndef RASCUNHO_TIPOS_H
#define RASCUNHO_TIPOS_H

#include <string>
#include <memory>
#include <unordered_map>
#include <vector>

// Identificador numérico de cada tipo internalizado
using Ty = int;
constexpr Ty NO_TYPE = static_cast<Ty>(-1);

// Representação de um tipo genérico
struct Tipo {
    virtual ~Tipo() = default;

    // Converte o tipo em uma string; útil para hashing
    virtual std::string str() const = 0;

    // Converte o tipo em uma string legível para o usuário; útil para
    // mensagens de erro
    virtual std::string show(bool plural = false) const = 0;

    // Operação de igualdade sobre tipos; novamente, essencial para a
    // implementação de hashing
    virtual bool operator==(const Tipo &outro) const = 0;
};

// Tipos primitivos da linguagem; constantes numéricas, simplesmente
enum Tipo_primitivo : Ty {
    TIPO_INVALIDO = -1 ,
    TIPO_INTEIRO = 0   ,
    TIPO_REAL          ,
    TIPO_LOGICO        ,
    TIPO_CARACTERE     ,
    TIPO_TEXTO         ,
    TIPO_VAZIO         ,
    NUM_TIPOS          ,
};

// Representações textuais dos tipos primitivos, definidas no arquivo src/enums.cpp.
// Ao modificar a enumeração acima, seja responsável e atualize essa função também.
extern const char *tipo_primitivo_text [NUM_TIPOS];

// Simplesmente um tipo primitivo, encapsulado em uma representação de objeto
struct Tipo_simples : Tipo {
    Tipo_primitivo t;
    Tipo_simples(Tipo_primitivo t) : t(t) {}

    std::string str() const override;
    std::string show(bool plural = false) const override;
    bool operator==(const Tipo &other) const override;
};

// Vetores são os tipos compostos homogêneos da linguagem. São formados por um
// tamanho e por um tipo correspondente ao seu conteúdo, e podem ter dimensão
// arbitrária
struct Tipo_vetor : Tipo {
    int length;
    std::shared_ptr<Tipo> tipo;

    Tipo_vetor(int length, std::shared_ptr<Tipo> tipo)
        : length(length), tipo(std::move(tipo)) {}

    std::string str() const override;
    std::string show(bool plural = false) const override;
    bool operator==(const Tipo &outro) const override;
};

// Questões de hashing e de igualdade para a implementação da internalização

struct Tipo_hash {
    std::size_t operator()(const std::shared_ptr<Tipo> &t) const {
        return std::hash<std::string>{}(t->str());
    }
};

struct Tipo_equal {
    std::size_t operator()(const std::shared_ptr<Tipo> &t1,
            const std::shared_ptr<Tipo> &t2) const {
        return *t1 == *t2;
    }
};

// Repositório de tipos internalizados
class Ty_repo {
public:
    Ty_repo();
    Ty get(std::unique_ptr<Tipo> tipo); // fornece um ID para o tipo dado
    Ty get_vec(int len, Ty tipo);       // fornece um ID para um tipo vetorial
    std::string show(Ty ty) const;      // fornece a representação textual

private:
    std::unordered_map<std::shared_ptr<Tipo>, Ty, Tipo_hash, Tipo_equal> ids_;
    std::vector<std::shared_ptr<Tipo>> tipos_;
};

namespace tipo {
    // Formas de verificação de tipos
    enum Checking {
        CHECK_NUMERICO = 0,
        CHECK_LOGICO,
        CHECK_EQUAL,
    };

    // Formas de determinação do tipo do resultado de uma operação a partir
    // dos tipos dos seus operandos
    enum Result {
        RES_NUMERICO = 0,
        RES_INTEIRO,
        RES_REAL,
        RES_LOGICO,
    };
};

#endif // RASCUNHO_TIPOS_H
