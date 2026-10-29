#include <stdio.h>

void print_char_array(char *strs_p, int n) {
  printf("regular order: ");
  for (int i = 0; i < n; i++) {
    printf("%c", *strs_p);
    strs_p++;
  }
  printf("\n");
}

void print_char_reverse(char *strs_p, int n) {
  printf("reverse order: ");
  strs_p += n - 1;
  for (int i = 0; i < n; i++) {
    printf("%c", *strs_p);
    strs_p--;
  }
  printf("\n");
}

int main(void) {
  printf("input string (maxlen = 32): ");

  char s[32];
  int c, cur = 0;

  while ((c = getchar()) != '\n' && c != EOF) {
    if (cur < 32) {
      s[cur] = c;
      cur++;
    }
  }

  print_char_array(s, cur);
  print_char_reverse(s, cur);
}