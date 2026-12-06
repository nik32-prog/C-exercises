CC = gcc
CFLAGS = -Wall -Wextra -g -std=c2x

PROGRAMS = \
	alloctest \
	cat2 \
	cntlines \
	cntspaces \
	cnttypes \
	cntwords \
	countsym \
	delcomtest \
	detab \
	entab \
	fahrtocels \
	getlngstln \
	helloworld \
	outln80 \
	point_in_triangle_test \
	syntax-check \
	thread-test \
	exercize2.2 \
	htoi \
	pi_estimate \
	integral_estimate \
	squeeze \
	any \
	setbits

.PHONY: all clean

all: $(PROGRAMS)

pi_estimate: pi_estimate.c
	$(CC) $(CFLAGS) $< -lm -o $@

syntax-check: syntax-check.c delcom.c splice.c delcom.h splice.h
	$(CC) $(CFLAGS) syntax-check.c delcom.c splice.c -o $@

alloctest: alloctest.c alloc.c alloc.h
	$(CC) $(CFLAGS) alloctest.c alloc.c -o $@

detab: detab.c splice.c splice.h
	$(CC) $(CFLAGS) detab.c splice.c -o $@

entab: entab.c splice.c splice.h
	$(CC) $(CFLAGS) entab.c splice.c -o $@

point_in_triangle_test: point_in_triangle_test.c
	$(CC) $(CFLAGS) $< -lm -o $@

thread-test: thread-test.c splice.h
	$(CC) $(CFLAGS) $< -pthread -lm -o $@

%: %.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(PROGRAMS)
