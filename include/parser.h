#ifndef RASCUNHO_PARSER_H
#define RASCUNHO_PARSER_H

#include <memory>
#include <vector>

#include "ast.h"
#include "tipos.h"

// Informação armazenada para cada símbolo no programa
struct SymInfo {
    Tipo t;
    SymInfo(Tipo t) : t(t) {}
};

// Informação sobre símbolos é armazenada usando um mapa plano de memória,
// pois cada símbolo (índice) se refere a uma entidade distinta no programa
using SymTable = std::vector<SymInfo>;

// Representação de um programa após análise
struct ParseResult {
    std::unique_ptr<AST_node> ast;
    std::unique_ptr<SymTable> table;
};

// Realiza a análise sintática/semântica do código-fonte fornecido
ParseResult parse(const char *source_code);

#endif // RASCUNHO_PARSER_H
