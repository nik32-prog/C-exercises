#include <stdio.h>
#include <string.h>

#define LIM 10000


int main(void) {
  char s[LIM], l[LIM];
  int i = 0, c;
  for (i = 0; i < LIM - 1 && (c = getchar()) != '\n' && c != EOF; i++) {
    s[i] = c;
  }
  s[i] = '\0';
  for (i = 0; i < LIM - 1; i++) {
    if ((c = getchar()) != '\n') {
      if (c != EOF) {
        l[i] = c;
      } else {
        break;
      }
    } else {
      break;
    }
  }
  l[i] = '\0';
  const char *cs = s;
  const char *cl = l;
  if (strcmp(cs, cl)) {
    printf("this excersize was solved correctly!\n");
  } else {
    printf("this excersize was not solved correctly...\n");
  }
  return 0;
}
