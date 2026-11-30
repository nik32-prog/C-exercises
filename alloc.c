#include "alloc.h"
static char *np = buf;

char *alloc(long unsigned int n) {
  
  if (buf + BUFSIZE - np >= n) {
    np += n;
    return np - n;
  } else {
    return 0;
  }
}


void afree(char *p) {
  if (p > buf && p < buf + BUFSIZE) {
    np = p;
  }
}
