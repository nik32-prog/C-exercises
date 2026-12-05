#include <stdio.h>
#include <string.h>

#define LIM 10000


void main(void) {
  signed char s[LIM], c, l[LIM];
  for (int i = 0; i < LIM - 1 && (c = getchar()) != '\n' && c != EOF; i++) {
    s[i] = c;
  }
  for (int i = 0; i < LIM - 1; i++) {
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
  if (strcmp(s, l)) {
    printf("this excersize was solved correctly!\n");
  } else {
    printf("this excersize was not solved correctly...\n");
  }
  return;
}
