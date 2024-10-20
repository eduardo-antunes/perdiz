#include <utf8proc.h>
#include "errors.h"

#include <string>
#include <string_view>
using std::string;
using std::string_view;

#include <fmt/core.h>
using fmt::print;
using fmt::format;

// Fornece o "título" para cada nível de severidade
static const char *level_text(Error_level level) {
    switch(level) {
        case LEVEL_ERROR: return "Erro";
        case LEVEL_WARNING: return "Aviso";
    }
    return "???";
}

// Imprime a mensagem de erro correspondente a esse objeto
void Error::print_msg(string_view filename) {
    print(stderr, "[!] {}: {}\n", level_text(level_), message());
    print("--> No arquivo {}, linha {}, coluna {}\n",
            filename, loc_.line, loc_.col);
}

string Scan_bad_utf8::message() {
    // Essa mensagem pode melhorar um pouco ainda
    return format("codificação UTF-8 incorreta. {}", utf8proc_errmsg(err_));
}

string Scan_unrecognized_error::message() {
    return format("símbolo '{}' não reconhecido", unrecognized_);
}

string Scan_bad_text_literal_error::message() {
    return "aspas abertas não foram fechadas (literal de texto incompleto)";
}

string Scan_bad_escape_sequence::message() {
    return format("sequência de escape '{}' não existe", esc_);
}
