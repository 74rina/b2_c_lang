#include <stdio.h>

void reverse_upper_lower(char *p) {
  while (*p != '\0' && *p != '\n') {
    if (*p >= 'a' && *p <= 'z') {
      printf("%c", *p - ('a' - 'A'));
    } else if (*p >= 'A' && *p <= 'Z') {
      printf("%c", *p + ('a' - 'A'));
    } else {
      printf("%c", *p);
    }
    p++;
  }
  printf("\n");
}

int main() {
  printf("input string: ");

  char s[257];
  if (fgets(s, sizeof(s), stdin) != NULL) {
    reverse_upper_lower(s);
  }
}
