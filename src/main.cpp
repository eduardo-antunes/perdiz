#include <cstdio>
#include "scanner.h"

int main() {
    const char *source = "seja precisão = 3.1_4";
    Scanner scan(source);
    scan.tokenize_all();
    return 0;
}
