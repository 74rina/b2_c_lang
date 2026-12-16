#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[]) {
  FILE *dst;

  if (argc < 2) {
    fprintf(stderr, "usage: %s file [file ...]\n", argv[0]);
    return 1;
  }
  dst = fopen(argv[1], "a");
  if (dst == NULL) {
    return 1;
  }

  for (int i = 2; i < argc; i++) {
    FILE *src;
    int c;

    if (strcmp(argv[1], argv[i]) == 0) {
      fclose(dst);
      return 1;
    }
    src = fopen(argv[i], "r");
    if (src == NULL) {
      fclose(dst);
      return 1;
    }

    while ((c = fgetc(src)) != EOF) {
      fputc(c, dst);
    }
    fclose(src);
  }

  fclose(dst);
  return 0;
}
