#include <stdio.h>

int main() {
  FILE *src = fopen("09-a-01.txt", "r");
  FILE *dst;
  int c;

  if (src == NULL) {
    return 1;
  }
  dst = fopen("09-a-03.txt", "a");
  if (dst == NULL) {
    fclose(src);
    return 1;
  }

  while ((c = fgetc(src)) != EOF) {
    fputc(c, dst);
  }
  fclose(src);
  fclose(dst);
  return 0;
}
