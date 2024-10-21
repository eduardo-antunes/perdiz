#ifndef RASCUNHO_DIAGNOSTICS_H
#define RASCUNHO_DIAGNOSTICS_H

#include <string>
#include <string_view>
#include <utf8proc.h>

#include "common.h"

// Definições gerais dos diagnósticos (erros, avisos, etc.) do compilador

// Tipos de diagnósticos
enum Diag_kind {
    DIAG_ERROR,
    DIAG_WARNING,
    DIAG_HINT,
};

// Representação genérica de um diagnósticos
class Diagnostic {
public:
    Loc loc_;
    virtual ~Diagnostic() = default;

    // Imprime o diagnóstico
    void display(std::string_view filename);

    // Fornece o tipo de diagnóstico. Útil, por exemplo, para contar quantos
    // de cada tipo existem em uma lista
    virtual Diag_kind kind() const = 0;

protected:
    Diagnostic(Loc loc): loc_(loc) {}

    // Título do nível de severidade do diagnóstico
    virtual const char *title() const = 0;

    // A mensagem do diagnóstico deve explicar sua causa e natureza; é definida
    // por cada tipo específico de diagnóstico
    virtual std::string message() const = 0;
};

// Um erro constitui um diagnóstico irrecuperável, que previne que a compilação
// possa ser completa com sucesso
class Error : public Diagnostic {
public:
    Diag_kind kind() const { return DIAG_ERROR; }

protected:
    Error(Loc loc): Diagnostic(loc) {}

private:
    const char *title() const { return "Erro"; }
};

// Um aviso é algo que foi feito de maneira incorreta, mas que não previne a
// realmente que a compilação aconteça corretamente
class Warning : public Diagnostic {
public:
    Diag_kind kind() const { return DIAG_WARNING; }

protected:
    Warning(Loc loc): Diagnostic(loc) {}

private:
    const char *title() const { return "Aviso"; }
};

// Uma dica é algo que está, estritamente falando, correto, mas que poderia
// ser melhorado
class Hint : public Diagnostic {
public:
    Diag_kind kind() const { return DIAG_HINT; }

protected:
    Hint(Loc loc): Diagnostic(loc) {}

private:
    const char *title() const { return "Dica"; }
};

#endif // RASCUNHO_DIAGNOSTICS_H
