#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SRC_LEN 256
#define DST_LEN 4

char *chop(char *s) {
  // fill in by yourself
  char *head = s;

  while (*s != '\0') {
    s++;
  }
  if (s > head && *(s - 1) == '\n') {
    *(s - 1) = '\0';
  }
  return head;
}

void print_ascii2(char *s, size_t n) {
  int i = 0;

  while (i++ < n)
    printf("%3d ", *s++);
  printf("\n");
}

char *safe_strncpy(char *dst, char *src, size_t n) {
  // fill in by yourself
  size_t i = 0;

  if (n == 0) {
    return dst;
  }

  while (i < n - 1 && src[i] != '\0') {
    dst[i] = src[i];
    i++;
  }
  while (i < n) {
    dst[i] = '\0';
    i++;
  }
  return dst;
}

int main() {
  char src[SRC_LEN], dst[DST_LEN];

  src[0] = '\0';

  printf("input a string: ");
  fgets(src, SRC_LEN, stdin);
  chop(src);

  printf("copied by strncpy(dst, src, %d): ", DST_LEN);
  print_ascii2(strncpy(dst, src, DST_LEN), DST_LEN);

  printf("copied by safe_strncpy(dst, src, %d): ", DST_LEN);
  print_ascii2(safe_strncpy(dst, src, DST_LEN), DST_LEN);

  return 0;
}
