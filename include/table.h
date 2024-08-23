#ifndef RASCUNHO_TABLE_H
#define RASCUNHO_TABLE_H

// A tabela de símbolos é uma estrutura que descreve cada uma das variáveis e
// constantes (genericamente chamados de símbolos) em um programa

#include <fmt/core.h>
#include <fmt/format.h>
#include <unordered_map>
#include <string_view>
#include <vector>
#include <string>

#include "tipos.h"

// Metadados associados a cada símbolo
struct SymbolInfo {
    std::string name;
    Tipo tipo;
};

class SymbolTable {
public:
    // Fornece o símbolo correspondente a um nome caso este já tenha sido
    // declarado; do contrário, retorna -1
    int symbol(std::string_view name) const;

    // Fornece o nome para o símbolo dado
    std::string_view name(int sym) const;

    // Declara uma nova variável/constante
    int insert(std::string_view name, Tipo t);

    friend class fmt::formatter<SymbolTable>;

private:
    std::vector<SymbolInfo> contents_;

    // Lookup de símbolos (índices) pelo nome
    std::unordered_map<std::string_view, int> symbols_;
};

// Impressão com fmt
template <> struct fmt::formatter<SymbolTable> {
    constexpr auto parse(format_parse_context &ctx) { return ctx.begin(); }
    template <typename Context>
        constexpr auto format(SymbolTable const& table, Context &ctx) const {
            decltype(table.contents_.size()) sym;
            for(sym = 0; sym < table.contents_.size(); ++sym) {
                auto &[name, tipo] = table.contents_[sym];
                fmt::format_to(ctx.out(), "{:3d} | {} | {}\n", sym,
                        name, tipo_text[tipo]);
            }
            return ctx.out();
        }
};

#endif // RASCUNHO_TABLE_H
