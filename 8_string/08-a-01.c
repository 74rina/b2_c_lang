#include <stdio.h>

void print_ascii(char *p) {
  while (*p != '\0') {
    printf("%d ", *p);
    p++;
  }
  printf("%d\n", *p); // null文字
}

int main() {
  printf("input string: ");

  char c[4]; // 最大3文字＋null
  if (fgets(c, sizeof(c), stdin) != NULL) {
    print_ascii(c);
  }
}