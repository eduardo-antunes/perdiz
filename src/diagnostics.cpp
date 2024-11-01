#include "diagnostics/core.h"

#include <string>
#include <sstream>
using std::string;
using std::istringstream;

#include <fmt/core.h>
using fmt::print;

// Macro de preguiçoso clássica
#define DO(n) for(int i = 0; i < (n); ++i)

// Fornece título do diagnóstico dada sua severidade
static const char *title(Severity sev) {
    switch(sev) {
        case Severity::Error: return "Erro";
        case Severity::Warning: return "Aviso";
        case Severity::Hint: return "Dica";
    }
    return "???";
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
        const char *source) {
    int line_num = 1;
    int erros = 0, avisos = 0, dicas = 0;
    bool first = true;

    string line;
    istringstream src {source};
    assert(std::getline(src, line)); // já inicializamos com a primeira linha
    for(auto &diag : diags) {
        const char *sev = title(diag->sev_);
        string msg = diag->message();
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
        print(stderr, "[!] {}: {}\n--> No arquivo {}, linha {}, coluna {}\n",
                sev, msg, filename, diag->loc_.line, diag->loc_.col);

        // Procuramos no código-fonte a linha de ocorrência do diagnóstico. Sim,
        // é um tanto quanto ineficiente fazer isso dessa maneira, mas o
        // desempenho no caminho de erro não é uma preocupação lá muito grande.
        // NOTE que aqui há a suposição de que a lista de diagnósticos está
        // ordenada
        while(line_num < diag->loc_.line) {
            assert(std::getline(src, line));
            line_num += 1;
        }
        int d = num_digits(line_num); // para alinhamento
        for(int i = 0; i < d + 2; ++i) print(" ");
        print("|\n");

        // A linha onde o diagnóstico ocorreu é impressa exatamente da maneira
        // que foi dada no código-fonte
        print(" {:{}d} | {}\n", line_num, d, line);
        for(int i = 0; i < d + 2; ++i) print(" ");
        print("|");

        // A localização do diagnóstico é sublinhada. Deve-se aqui testar o
        // tamanho da localização, pois um tamanho negativo indica que ela
        // estende-se de sua coluna de início até o final da linha
        for(int i = 0; i < diag->loc_.col; ++i) print(" ");
        int underline_len = (diag->loc_.length < 0) ?
            static_cast<int>(line.size()) - diag->loc_.col + 1
            : diag->loc_.length;
        for(int i = 0; i < underline_len; ++i) print("^");
        print("\n");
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
        print(". Parabéns!");
    print("\n");
}
