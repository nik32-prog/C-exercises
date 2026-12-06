#include <stdio.h>
#include <stdlib.h>
#define MXLEN 100

void usage_inform(char arg[]) {
  printf("usage: %s\nx: number\np: start position\nn: bits from start position\ny: modifier\nn bits from start position p of x will be overwritten with the n last bits of y\n", arg);
}

unsigned int get_end_bits(unsigned int x, int n) {
  unsigned int mask = ~(~0 << n);
  return x & mask;
}

int main(int argc, char *argv[]) {
  int c, i = 0, x, p, n, y;
  char s[MXLEN];
  while ((c = getchar()) != '\n' && c != EOF) {
    s[i] = c;
    i++;
    if (i >= MXLEN) {
      printf("not enough space in buffer...\n");
      return -1;
    }
  }
  s[i] = '\0';
  x = atoi(s);
  if (c == EOF) {
    usage_inform(argv[0]);
    return -1;
  }
  i = 0;
  while ((c = getchar()) != '\n' && c != EOF) {
    s[i] = c;
    i++;
    if (i >= MXLEN) {
      printf("not enough space in buffer...\n");
      return -1;
    }
  }
  s[i] = '\0';
  p = atoi(s);
  if (c == EOF) {
    usage_inform(argv[0]);
    return -1;
  }
  i = 0;
  while ((c = getchar()) != '\n' && c != EOF) {
    s[i] = c;
    i++;
    if (i >= MXLEN) {
      printf("not enough space in buffer...\n");
      return -1;
    }
  }
  s[i] = '\0';
  n = atoi(s);
  i = 0;
  while ((c = getchar()) != '\n' && c != EOF) {
    s[i] = c;
    i++;
    if (i >= MXLEN) {
      printf("not enough space in buffer...\n");
      return -1;
    }
  }
  s[i] = '\0';
  y = atoi(s);
  // x, p, n, y are now defined...
  // time to do some math!!!
  unsigned int new_y = get_end_bits((unsigned int)y, n);
  // printf("%d\n", new_y);
  unsigned int sub_x = get_end_bits(((unsigned int)x >> (p + 1 - n)), n);
  unsigned int tmp_x = (unsigned int)x - sub_x << (p - n);
  unsigned int new_x = tmp_x + new_y << (p - n);
  printf("%d\n", new_x);
  return 0;
}
