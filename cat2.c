#include <stdio.h>

int main() {
  int tmp;
  tmp = getchar();

  while (tmp != EOF) {
    switch (tmp) {
      case '\t':
        printf("\\t");
        break;
      case '\b':
        printf("\\b");
        break;
      case '\\':
        printf("\\\\");
        break;
      default:
        putchar(tmp);
        break;
    }
    
    tmp = getchar();
  }
  return 0;
}
