#!/bin/sh
# ------------------------------------------------------------------------------
# check-leaks.sh: compila o programa (caso ele já não tenha sido compilado ou
# mudanças tenham sido feitas no código) e executa-o pela ferramenta valgrind,
# gerando um relatório de vazamentos de memória no arquivo leaks.txt
# ------------------------------------------------------------------------------

ninja -C build/
echo 'Gerando relatório...'
valgrind --leak-check=full \
         --show-leak-kinds=all \
         --track-origins=yes \
         --verbose \
         --log-file=leaks.txt \
         ./build/perdiz
