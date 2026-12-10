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

char *strrev(char *dst, char *src, size_t n) {
  // fill in by yourself
  size_t len = strlen(src);
  size_t i = 0;

  if (n == 0) {
    return dst;
  }

  while (i < n - 1 && i < len) {
    dst[i] = src[len - 1 - i];
    i++;
  }
  dst[i] = '\0';
  return dst;
}

int main() {
  char src[SRC_LEN], dst[DST_LEN];

  src[0] = '\0';

  printf("input a string: ");
  fgets(src, SRC_LEN, stdin);
  chop(src);

  printf("reversed: %s\n", strrev(dst, src, DST_LEN));

  return 0;
}
