# Esse makefile se destina à compilação dos programas em C produzidos pelo
# compilador, e não ao compilador em si.

CC=gcc
LDFLAGS=`pkg-config --libs libutf8proc`
CFLAGS=-Ilib -ggdb `pkg-config --cflags libutf8proc`

a.out: out.o perdiz_prelude.o
	$(CC) -o $@ $^ $(LDFLAGS)

out.o: out.c lib/perdiz_prelude.h
	$(CC) $(CFLAGS) -c -o $@ $<

perdiz_prelude.o: lib/perdiz_prelude.c lib/perdiz_prelude.h
	$(CC) $(CFLAGS) -c -o $@ $<

.PHONY: clean
clean:
	rm *.o a.out
