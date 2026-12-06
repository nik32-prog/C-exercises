#include <stdio.h>
#define MXLEN 100000

bool search(char s[], int c) {
  for(int i = 0; s[i] != '\0'; i++) {
    if (s[i] == c) {
      return true;
    }
  }
  return false;
}

int main(void) {
  char s[MXLEN], l[MXLEN];
  int c, i = 0;
  while ((c = getchar()) != '\n' && c != EOF) {
    s[i] = c;
    i++;
  }
  s[i] = '\0';
  i = 0;
  if (c == EOF) {
    printf("must have two strings (lines)\n");
    return -1;
  }
  while ((c = getchar()) != '\n' && c != EOF) {
    l[i] = c;
    i++;
  }
  l[i] = '\0';
  for(i = 0; l[i] != '\0'; i++) {
    if (search(s, l[i])) {
      printf("found match at index %d (in the second line)\n", i + 1);
      return 0;
    }
  }
  printf("no matches found...\n");
  return 0;
}
