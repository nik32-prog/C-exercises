CC = gcc
CFLAGS = -Wall -Wextra -g
CFMATH = -Wall -Wextra -g -lm

syntax-check: syntax-check.c delcom.c splice.c delcom.h splice.h
	$(CC) $(CFLAGS) syntax-check.c delcom.c splice.c -o syntax-check

alloctest: alloctest.c alloc.h alloc.c
	$(CC) $(CFLAGS) alloctest.c alloc.h alloc.c -o alloctest

cat2: cat2.c
	$(CC) $(CFLAGS) cat2.c -o cat2

cntlines: cntlines.c
	$(CC) $(CFLAGS) cntlines.c -o cntlines

cntspaces: cntspaces.c
	$(CC) $(CFLAGS) cntspaces.c -o cntspaces

point_in_triangle_test: point_in_triangle_test.c
	$(CC) $(CFMATH) point_in_triangle_test.c -o point_in_triangle_test

clean:
	rm -f syntax-check alloctest cat2 cntlines point_in_triangle_test
	
