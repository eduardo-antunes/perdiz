#ifndef RASCUNHO_ERRORS_H
#define RASCUNHO_ERRORS_H

#include <string>
#include <string_view>
#include <utf8proc.h>

// Esse módulo define representações para todos os erros possíveis durante a
// fase de análise do compilador. Isso inclui erros léxicos, sintáticos e
// semânticos. Formalmente, um erro pode ser pensado como uma tupla
// (E, G, L, S):
// - E: natureza e causa do erro
// - G: gravidade do erro (erro p.d., aviso, etc.)
// - L: localização do erro no código-fonte
// - S: sugestão de reparo (opcional)

// Localização no código-fonte
struct Loc { int line, col, end_col; };

// Gravidades de erro possíveis
enum Error_level {
    LEVEL_ERROR,
    LEVEL_WARNING,
};

// Representação genérica de um erro
class Error {
public:
    Loc loc_;
    Error_level level_;
    virtual ~Error() = default;

    // Imprime a mensagem de erro correspondente a esse objeto
    void print_msg(std::string_view filename);

protected:
    Error(Loc loc, Error_level level = LEVEL_ERROR)
        : loc_(loc), level_(level) {}

    // Uma mensagem de erro padrão imprime a localização do erro e uma
    // explicação extra a seu próprio respeito: essa explicação é a mensagem
    // propriamente dita, retornada por esse método
    virtual std::string message() = 0;
};

// Erro léxico: codificação UTF-8 incorreta
class Scan_bad_utf8 : public Error {
public:
    Scan_bad_utf8(Loc loc, utf8proc_ssize_t err)
        : Error(loc, LEVEL_ERROR), err_(err) {}

private:
    utf8proc_ssize_t err_;
    std::string message();
};

// Erro léxico: símbolo não reconhecido
class Scan_unrecognized_error : public Error {
public:
    Scan_unrecognized_error(Loc loc, std::string_view unrecognized)
        : Error(loc, LEVEL_ERROR), unrecognized_(unrecognized) {}

private:
    std::string_view unrecognized_; // referência ao código-fonte por enquanto
    std::string message();
};

// Erro léxico: literal de texto foi aberto, mas não foi fechado
class Scan_bad_text_literal_error : public Error {
public:
    Scan_bad_text_literal_error(Loc loc): Error(loc, LEVEL_ERROR) {}

private:
    std::string message();
};

// Erro léxico: sequência de escape não reconhecida
class Scan_bad_escape_sequence : public Error {
public:
    Scan_bad_escape_sequence(Loc loc, std::string_view esc)
        : Error(loc, LEVEL_WARNING), esc_(esc) {}

private:
    std::string_view esc_; // referência ao código-fonte
    std::string message();
};

#endif // RASCUNHO_ERRORS_H
