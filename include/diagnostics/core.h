#ifndef RASCUNHO_DIAG_CORE_H
#define RASCUNHO_DIAG_CORE_H

#include <memory>
#include <string>
#include <vector>

#include "str.h"
#include "tipos.h"
#include "diagnostics/loc.h"

// Um diagnóstico é qualquer coisa que deve ser comunicada ao usuário como
// resultado da análise do código-fonte. Diagnósticos se apresentam em diversos
// níveis de severidade e podem ser emitidos de diversos lugares. Todos eles são
// reportados de maneira relativamente uniforme

// Níveis de severidade de um diagnóstico
enum class Severity {
    Error,   // diagnósticos irrecuperáveis
    Warning, // diagnósticos recuperáveis
    Hint,    // coisas que estão corretas, mas poderiam ser melhores
};

// Contexto necessário à exibição de diagnósticos individuais
struct Diag_context {
    const String_repo *strings;
    const Ty_repo *tipos;
};

// Diagnóstico genérico
class Diagnostic {
public:
    Loc loc_;      // localização
    Severity sev_; // severidade
    virtual ~Diagnostic() = default;

    // A mensagem do diagnóstico deve explicar sua causa e natureza; é definida
    // por cada tipo específico de diagnóstico. Método mais importante
    virtual std::string message(Diag_context ctx) const = 0;

protected:
    // Impossível construir um diagnóstico abstrato diretamente
    Diagnostic(Severity severity, Loc loc): loc_(loc), sev_(severity) {}
};

// Permite ordenar diagnósticos por sua localização no código-fonte
inline bool operator<(const std::unique_ptr<Diagnostic> &a,
        const std::unique_ptr<Diagnostic> &b) {
    return a->loc_ < b->loc_;
}

// -----------------------------------------------------------------------------

// Atalho para descrever uma coleção linear de diagnósticos
using Diagnostics = std::vector<std::unique_ptr<Diagnostic>>;

// Para padronizar a emissão de diagnósticos, todas as classes capazes de
// fazê-lo extendem essa classe. Ela se chamava DiagGen antes, mas o nome novo
// é muito mais legal, eu diria
class Doctor {
public:
    Doctor(Diagnostics &diags): diags_(diags) {}

protected:
    // O doutor toma uma referência à coleção de diagnósticos para que ela
    // possa ser compartilhada entre múltiplos doutores. Está vendo o quanto
    // esse nome é legal?
    Diagnostics &diags_;

    // Constrói e acrescenta um diagnóstico à lista. A parte mais importante
    // desse método é que ele esconde a estrutura de dados específica usada para
    // coletar diagnósticos, o que permite alterá-la facilmente
    template<typename T, typename... Args>
    void report(Args... args) {
        auto d = std::make_unique<T>(std::forward<Args>(args)...);
        diags_.push_back(std::move(d));
    }
};

// Exibe os diagnósticos dados de maneira legível para o usuário final
void display_diagnostics(const Diagnostics &diags, const char *filename,
        const char *source, Diag_context ctx);

#endif // RASCUNHO_DIAG_CORE_H
