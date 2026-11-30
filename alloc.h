#ifndef ALLOC_HDR
#define ALLOC_HDR 1
#define BUFSIZE 10000000
static char buf[BUFSIZE];
static char *np;

char *alloc(long unsigned int n);


void afree(char *p);
#endif
