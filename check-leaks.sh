#!/bin/sh
ninja -C build/
echo 'Gerando relatório...'
valgrind --leak-check=full \
         --show-leak-kinds=all \
         --track-origins=yes \
         --verbose \
         --log-file=leaks.txt \
         ./build/rasc
