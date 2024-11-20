#ifndef RASCUNHO_DIAG_PARSER_H
#define RASCUNHO_DIAG_PARSER_H

#include "tipos.h"
#include "tokens.h"
#include "diagnostics/core.h"

#include <string>
#include <sstream>
#include <fmt/core.h>

// Diagnósticos para o parser. Como não há, nesse compilador, separação de
// fases para as análises sintática e semântica, os diagnósticos aqui definidos
// são de ambas as naturezas. Erros sintáticos e semânticos são tratados de
// maneira ligeiramente diferente no parser, mas são basicamente a mesma coisa
// no que diz respeito à comunicação com o usuário

namespace parse_diag {

    // Alguns erros no parser acontecem em apenas um ponto e não são distintos
    // o suficiente para justificar uma classe de erro somente para si. Essa
    // classe serve para esses casos
    class unique_err : public Diagnostic {
    public:
        unique_err(Loc loc, const char *msg)
            : Diagnostic(Severity::Error, loc), message_(msg) {}
        std::string message(Diag_context ctx) const { return std::string(message_); }

    private:
        const char *message_;
    };

    // Token inesperado no fluxo de tokens. Esse é um erro bastante comum
    class unexpected_token : public Diagnostic {
    public:
        unexpected_token(Token tok, Token_t expected)
            : Diagnostic(Severity::Error, tok.loc), tok_(tok.tipo)
            , expected_({expected}) {}

        unexpected_token(Token tok, std::vector<Token_t> expected_toks)
            : Diagnostic(Severity::Error, tok.loc), tok_(tok.tipo)
            , expected_(expected_toks) {}

    private:
        Token_t tok_;
        std::vector<Token_t> expected_; // NOTA pelo menos um elemento aqui

        std::string message(Diag_context ctx) const {
            std::ostringstream s;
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
    };

    // Erro de token inesperado, mas as expectativas do que podia ser dado em
    // vez do token obtido são mais amplas do que um ou alguns tokens
    // específicos, de modo que um texto explicativo é melhor
    class unexpected_element : public Diagnostic {
    public:
        unexpected_element(Token tok, const char *expected)
            : Diagnostic(Severity::Error, tok.loc), tok_(tok.tipo), message_(expected) {}

    private:
        Token_t tok_;
        const char *message_;

        std::string message(Diag_context ctx) const {
            return fmt::format("esperava {}. Em vez disso, encontrei {}",
                    message_, token_text[tok_]);
        }
    };

    // Referência à um símbolo que não foi definido
    class undefined_ref : public Diagnostic {
    public:
        undefined_ref(Loc loc, Str identifier, bool is_const)
            : Diagnostic(Severity::Error, loc), id_(identifier), is_const_(is_const) {}

    private:
        Str id_;
        bool is_const_;

        std::string message(Diag_context ctx) const {
            return fmt::format("{} {} não está definida no escopo onde foi usada",
                    is_const_ ? "constante" : "variável", ctx.strings->show(id_));
        }
    };

    // Redeclaração de uma variável/constante em um escopo
    class redeclaration : public Diagnostic {
    public:
        redeclaration(Loc loc, Str identifier, bool is_const)
            : Diagnostic(Severity::Error, loc), id_(identifier), is_const_(is_const) {}

    private:
        Str id_;
        bool is_const_;

        std::string message(Diag_context ctx) const {
            return fmt::format("{} {} já havia sido declarada nesse escopo",
                    is_const_ ? "constante" : "variável", ctx.strings->show(id_));
        }
    };

    // Erro de tipo inesperado. Esse é um erro muito semelhante ao de token
    // inesperado, mas é semântico em vez de sintático. Até a implementação da
    // mensagem é parecida, o que sugere o uso de algum tipo de herança - mas
    // eu não quis ir tão longe, me pareceu excessivo
    class unexpected_type : public Diagnostic {
    public:
        unexpected_type(Loc loc, Ty tipo, Ty expected)
            : Diagnostic(Severity::Error, loc), tipo_(tipo), expected_({expected}) {}

        unexpected_type(Loc loc, Ty tipo, std::vector<Ty> expected_tipos)
            : Diagnostic(Severity::Error, loc), tipo_(tipo), expected_(expected_tipos) {}

    private:
        Ty tipo_;
        std::vector<Ty> expected_;

        // Quebrado, completamente
        std::string message(Diag_context ctx) const {
            std::ostringstream s;
            s << "esperava valor do tipo " << ctx.tipos->show(expected_[0]);
            if(expected_.size() > 1) {
                for(auto it = expected_.begin() + 1;
                        it != expected_.end() - 1; ++it)
                    s << ", " << ctx.tipos->show(*it);
                s << " ou " << ctx.tipos->show(expected_[expected_.size() - 1]);
            }
            s << ". Em vez disso, obtive um valor do tipo " << ctx.tipos->show(tipo_);
            return s.str();
        }
    };

    // Tentativa de alterar o valor uma constante
    class change_const : public Diagnostic {
    public:
        change_const(Loc loc, Str identifier)
            : Diagnostic(Severity::Error, loc), id_(identifier) {}

    private:
        Str id_;

        std::string message(Diag_context ctx) const {
            return fmt::format("tentativa de alterar o valor da constante {}", 
                    ctx.strings->show(id_));
        }
    };
}

#endif // RASCUNHO_DIAG_PARSER_H
