CC = gcc
CFLAGS = -Wall -Wextra -g

syntax-check: syntax-check.c delcom.c splice.c delcom.h splice.h
	$(CC) $(CFLAGS) syntax-check.c delcom.c splice.c -o syntax-check

clean:
	rm -f syntax-check
