#include "parser.h"
#include "scanner.h"
#include "tipos.h"
#include "tokens.h"
#include "utf8proc.h"
#include "diagnostics.h"

#include <string>
#include <sstream>
#include <string_view>
using std::string;
using std::string_view;
using std::ostringstream;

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

}

// Mensagens de diagnósticos sintáticos e semânticos (utilizadas no Parser)
namespace parse_diag {

        string unexpected_token::message() const {
            ostringstream s;
            s << "esperava " << token_text[expected_[0]];
            if(expected_.size() > 1) {
                for(auto it = expected_.begin() + 1;
                        it != expected_.end() - 1; ++it)
                    s << ", " << token_text[*it];
                s << " ou " << token_text[expected_[expected_.size() - 1]];
            }
            s << ". Em vez disso, encontrei " << token_text[tok_];
            return s.str();
        }

        string unexpected_token2::message() const {
            return format("esperava {}. Em vez disso, encontrei {}",
                    msg_, token_text[tok_]);
        }

        string undefined_ref::message() const {
            return format("{} {} não está definida no escopo onde foi usada",
                    is_const_ ? "constante" : "variável", id_);
        }

        string redeclaration::message() const {
            return format("{} {} já havia sido declarada nesse escopo",
                    is_const_ ? "constante" : "variável", id_);
        }

        string incorrect_type::message() const {
            ostringstream s;
            s << "esperava valor do tipo " << tipo_text[expected_[0]];
            if(expected_.size() > 1) {
                for(auto it = expected_.begin() + 1;
                        it != expected_.end() - 1; ++it)
                    s << ", " << tipo_text[*it];
                s << " ou " << tipo_text[expected_[expected_.size() - 1]];
            }
            s << ". Em vez disso, obtive um valor do tipo " << tipo_text[tipo_];
            return s.str();
        }

        string change_const::message() const {
            return format("tentativa de alterar o valor da constante {}", id_);
        }

}

// Exibe todos os diagnósticos
void DiagnosticVec::display(const char *filename) {
    int erros = 0, avisos = 0;
    while(true) {
        auto diag = pop();
        if(diag == nullptr) break;
        switch(diag->kind()) {
            case DIAG_ERROR: ++erros; break;
            case DIAG_WARNING: ++avisos; break;
            case DIAG_HINT: break;
        }
        diag->display(filename);
    }
    print("{} erros, {} avisos\n", erros, avisos);
}
