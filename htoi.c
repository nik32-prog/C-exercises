#include <stdio.h>
#define MXLEN 1000

bool is_space(int s) {
  if (s == '\n' || s == ' ' || s == '\t' || s == '\v') {
    return true;
  } else {
    return false;
  }
}

int get_hex_digit(int s) {
  if (s >= '0' && s <= '9') {
    return s - '0';
  } else if (s == 'a' || s == 'A') {
    return 10;
  } else if (s == 'b' || s == 'B') {
    return 11;
  } else if (s == 'c' || s == 'C') {
    return 12;
  } else if (s == 'd' || s == 'D') {
    return 13;
  } else if (s == 'e' || s == 'E') {
    return 14;
  } else if (s == 'f' || s == 'F') {
    return 15;
  } else {
    return -1;
  }
}

int main(void) {
  int c;
  for (c = ' '; is_space(c); c = getchar()) {
    ; // skip all spaces at the start
  }
  if (c == '0') {
    c = getchar();
    if (c == 'x' || c == 'X') {
      c = getchar();
    } else {
      printf("error: unrecognized prefix...\nthere should either be no prefix\nor a prefix of \"0x\" or \"0X\"\n");
      return -1;
    }
  }
  static long long unsigned int result = 0;
  do {
    int h;
    if ((h = get_hex_digit(c)) != -1) {
      result = result * 16 + h;
    } else if (c == EOF) {
      ; // skip the case when c is eof but the loop executes...
    } else if (is_space(c)) {
      break;
    } else {
      printf("unrecognized hex character: %c\n exiting...\n", c);
      return -1;
    }
  } while ((c = getchar()) != EOF);
  printf("%lld\n", result);
  return 0;
}
