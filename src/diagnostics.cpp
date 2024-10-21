#include "scanner.h"
#include "utf8proc.h"
#include "diagnostics.h"

#include <string>
#include <string_view>
using std::string;
using std::string_view;

#include <fmt/core.h>
using fmt::print;
using fmt::format;

// Imprime a mensagem de diagnóstico completa
void Diagnostic::display(string_view filename) {
    print(stderr, "[!] {}: {}\n", title(), message());
    print(stderr, "--> No arquivo {}, linha {}, coluna {}\n",
            filename, loc_.line, loc_.col);
}

// Mensagens de diagnósticos léxicos (utilizadas no Scanner)
namespace scan_diag {

    string bad_utf8::message() const {
        // Essa mensagem pode melhorar um pouco ainda, eu acredito
        return format("codificação UTF-8 incorreta. {}", utf8proc_errmsg(error_code_));
    }

    string unrecognized::message() const {
        return format("símbolo '{}' não reconhecido", ch_);
    }

    string bad_text::message() const {
        return "aspas abertas não foram fechadas (literal de texto incompleto)";
    }

    string fake_escape_sequence::message() const {
        return format("sequência de escape '{}' não existe", escape_);
    }

};
