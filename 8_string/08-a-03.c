#include <stdio.h>

void print_ascii(char *p) {
  while (*p != '\0') {
    printf("%d ", *p);
    p++;
  }
  printf("%d\n", *p); // null文字
}

char *chop(char *s) {
  char *head = s;

  while (*s != '\0') {
    s++;
  }
  if (s > head && *(s - 1) == '\n') {
    *(s - 1) = '\0';
  }
  return head;
}

int main() {
  printf("input string: ");

  char c[4];
  if (fgets(c, sizeof(c), stdin) != NULL) {
    printf("before chop: ");
    print_ascii(c);
    printf(" after chop: ");
    print_ascii(chop(c));
  }
}