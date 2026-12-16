#include <stdio.h>

int main() {
  FILE *fp = fopen("09-a-01.txt", "r");
  int c;

  if (fp == NULL) {
    return 1;
  }

  while ((c = fgetc(fp)) != EOF) {
    printf("%c", c);
  }
  fclose(fp);
  return 0;
}