#include "diagnostics/core.h"
#include "utf8-utils.h"

#include <string>
#include <sstream>
#include <string_view>
using std::string;
using std::istringstream;
using std::string_view;

#include <fmt/core.h>
using fmt::print;

// Códigos de cor ANSI. Eu vou só confiar que funciona aqui, mas, idealmente,
// as capacidade do terminal onde as mensagens são impressas deveriam ser
// testadas. Deveria-se checar se sequer estamos imprimindo em um terminal,
// também; mas, por enquanto, não farei nada disso
const char *red     = "\033[1;31m";
const char *magenta = "\033[1;35m";
const char *green   = "\033[1;32m";
const char *reset   = "\033[0m";


// Fornece a cor do diagnóstico dada sua severidade
static const char *diag_color(Severity sev) {
    switch(sev) {
        case Severity::Error: return red;
        case Severity::Warning: return magenta;
        case Severity::Hint: return green;
    }
    return "???"; // não deveria acontecer
}

// Fornece título do diagnóstico dada sua severidade
static const char *diag_title(Severity sev) {
    switch(sev) {
        case Severity::Error: return "Erro";
        case Severity::Warning: return "Aviso";
        case Severity::Hint: return "Dica";
    }
    return "???"; // não deveria acontecer
}

// Fornece o número de dígitos em um inteiro
static int num_digits(int n) {
    int digits = 0;
    do {
        n /= 10;
        digits += 1;
    } while(n);
    return digits;
}

// Exibe os diagnósticos dados de maneira legível para o usuário final
void display_diagnostics(const Diagnostics &diags, const char *filename,
        const char *source, Diag_context ctx) {
    int line_num = 1;
    int erros = 0, avisos = 0, dicas = 0;
    bool first = true;

    string line;
    istringstream src {source};
    assert(std::getline(src, line)); // já inicializamos com a primeira linha
    for(auto &diag : diags) {
        Loc loc = diag->loc_;
        const char *color = diag_color(diag->sev_);
        const char *title = diag_title(diag->sev_);
        // Contagem de erros, avisos e dicas
        switch(diag->sev_) {
            case Severity::Error: erros += 1; break;
            case Severity::Warning: avisos += 1; break;
            case Severity::Hint: dicas += 1; break;
        }

        if(!first) print("\n");
        else first = false;
        // O cabeçalho da diagnóstico contém sua severidade, sua mensagem e sua
        // localização exata no código-fonte
        print(stderr, "{}[!] {}:{} {}\n"
                "{}-->{} No arquivo {}, linha {}, coluna {}\n",
                color, title, reset, diag->message(ctx),
                color, reset, filename, loc.line, loc.col);

        // Procuramos no código-fonte a linha de ocorrência do diagnóstico. Sim,
        // é um tanto quanto ineficiente fazer isso dessa maneira, mas o
        // desempenho no caminho de erro não é uma preocupação lá muito grande.
        // NOTE que aqui há a suposição de que a lista de diagnósticos está
        // ordenada
        while(line_num < loc.line) {
            assert(std::getline(src, line));
            line_num += 1;
        }
        int d = num_digits(line_num); // para alinhamento
        for(int i = 0; i < d + 2; ++i) print(" ");
        print("{}|{}\n", color, reset);

        // A linha diagnosticada é impressa da maneira que foi dada
        print(" {}{} |{} {}\n", color, line_num, reset, line);
        for(int i = 0; i < d + 2; ++i) print(" ");
        print("{}|{}", color, reset);

        // A localização do diagnóstico é sublinhada. Deve-se aqui testar o
        // tamanho da localização, pois um tamanho negativo indica que ela
        // estende-se de sua coluna de início até o final da linha
        int underline_len = (loc.length < 0) ?
            utf8::count_ch32(line.data()) - loc.col + 1
            : loc.length;

        for(int i = 0; i < loc.col; ++i) print(" ");
        print("{}", color);
        for(int i = 0; i < underline_len; ++i) print("~");
        print("{}\n", reset);
    }

    // Ao final da lista de diagnósticos, imprimimos os contadores e uma
    // mensagem de parabéns caso ela esteja vazia, para alegrar o usuário :)
    if(!first) print("\n");
    print("{} erro", erros);
    if(erros != 1) print("s");
    print(", {} aviso", avisos);
    if(avisos != 1) print("s");
    if(dicas > 0) {
        print(", {} dica", dicas);
        if(dicas != 1) print("s");
    }
    if(erros == 0 && avisos == 0 && dicas == 0)
        print(". Bom trabalho!");
    print("\n");
}
