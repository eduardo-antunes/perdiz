#include "tipos.h"
#include "table.h"
#include "symbols.h"

// Imprime a tabela de símbolos de uma forma legível
void table_print(const SymbolTable &table, const StringInterner &interner) {
    for(auto &[sym, info] : table) {
        auto name = interner.get_string(sym).data();
        printf("%3d | %s | %s\n", sym, name, tipo_text[info.tipo]);
    }
}
