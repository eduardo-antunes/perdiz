#pragma once

// Define códigos de cores e macros auxiliares para uma impressão mais rica e
// agradável em terminais que seguem o padrão ANSI (basicamente todos)

#define RED    "\033[1;31m"
#define GREEN  "\033[1;32m"
#define YELLOW "\033[1;33m"
#define BLUE   "\033[0;34m"
#define RESET  "\033[0m"

#define print_color(color, fmt, ...) \
    printf("%s" fmt RESET, color, __VA_ARGS__)

#define fprint_color(file, color, fmt, ...) \
    fprintf(file, "%s" fmt RESET, color, __VA_ARGS__)

#define fputs_color(file, color, text) \
    fprintf(file, "%s" text RESET, color)
