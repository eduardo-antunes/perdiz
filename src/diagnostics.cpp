#include "diagnostics/core.h"

#include <string>
using std::string;

#include <fmt/core.h>
using fmt::print;

// Fornece título do diagnóstico dada sua severidade
static const char *title(Severity sev) {
    switch(sev) {
        case Severity::Error: return "Erro";
        case Severity::Warning: return "Aviso";
        case Severity::Hint: return "Dica";
    }
    return "???";
}

// Exibe os diagnósticos dados de maneira legível para o usuário final
void display_diagnostics(const Diagnostics &diags, const char *filename,
        const char *source) {
    bool first = true;
    for(auto &diag : diags) {
        const char *t = title(diag->sev_);
        string msg = diag->message();

        if(!first) print("\n");
        else first = false;
        print(stderr, "[!] {}: {}\n--> No arquivo {}, linha {}, coluna {}\n",
                t, msg, filename, diag->loc_.line, diag->loc_.col);
    }
}
