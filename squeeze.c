#include <stdio.h>

#define MXLEN 100000

void squeezeSym(char s[], int c) {
  int i, j;
  for(i = 0, j = 0; s[i] != '\0'; i++) {
    if (s[i] != c) {
      s[j++] = s[i];
    }
  }
  s[j] = '\0';
  return;
}

int main(void) {
  char s[MXLEN], l[MXLEN];
  int  c, i = 0;
  while ((c = getchar()) != '\n' && c != EOF) {
    s[i++] = c;
  }
  if (c == EOF) {
    printf("need two lines to squeeze!\n");
    return -1;
  }
  s[i] = '\0';
  i = 0;
  while ((c = getchar()) != '\n' && c != EOF) {
    l[i++] = c;
  }
  l[i] = '\0';
  for(int j = 0; j < i; j++) {
    squeezeSym(s, l[j]);
  }
  printf("\n");
  printf("%s", s);
  printf("\n\n");
  return 0;
}
