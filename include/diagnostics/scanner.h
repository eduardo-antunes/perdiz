#ifndef RASCUNHO_DIAG_SCANNER_H
#define RASCUNHO_DIAG_SCANNER_H

#include <string>
#include <fmt/core.h>

#include "utf8-utils.h"
#include "diagnostics/core.h"

// Diagnósticos léxicos. São poucos, mas significativos

namespace scan_diag {

    // Erro de codificação UTF-8. Provavelmente o erro léxico mais
    // irrecuperável, pois o compilador só dá suporte a UTF-8
    class bad_utf8 : public Diagnostic {
    public:
        bad_utf8(Loc loc, utf8::error_t error_code)
            : Diagnostic(Severity::Error, loc), error_code_(error_code) {}

    private:
        utf8::error_t error_code_;

        std::string message(Diag_context ctx) const {
            // Essa mensagem pode melhorar um pouco ainda, eu acredito
            const char *error = utf8::errormsg(error_code_);
            return fmt::format("codificação UTF-8 incorreta. {}", error);
        }
    };

    // Caractere não reconhecido
    class unrecognized : public Diagnostic {
    public:
        unrecognized(Loc loc, std::string_view unrecog)
            : Diagnostic(Severity::Error, loc), ch_(unrecog) {}

    private:
        std::string_view ch_;

        std::string message(Diag_context ctx) const {
            return fmt::format("símbolo '{}' não reconhecido", ch_);
        }
    };

    // Literal de texto foi aberto, mas não foi fechado
    class bad_text : public Diagnostic {
    public:
        bad_text(Loc loc): Diagnostic(Severity::Error, loc) {}

    private:
        std::string message(Diag_context ctx) const {
            return "aspas abertas não foram fechadas"
                " (literal de texto incompleto)";
        }
    };

    // Sequência de escape inexistente foi usada
    class fake_escape_sequence : public Diagnostic {
    public:
        fake_escape_sequence(Loc loc, std::string_view esc)
            : Diagnostic(Severity::Warning, loc), escape_(esc) {}

    private:
        std::string_view escape_;

        std::string message(Diag_context ctx) const {
            return fmt::format("sequência de escape '{}' não existe", escape_);
        }
    };
}

#endif // RASCUNHO_DIAG_SCANNER_H
