# Para compilações de desenvolvimento
libperdiz_prelude.a: prelude.c perdiz_prelude.h
	$(CC) -c -o prelude.o $<
	ar rcs $@ prelude.o
	rm prelude.o

# Para compilações de instalação
libperdiz_prelude.so: prelude.c perdiz_prelude.h
	$(CC) -shared -o $@ -fPIC $<
