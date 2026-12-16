#include <stdio.h>

int is_word_char(int c) {
  return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
         (c >= '0' && c <= '9') || c == '\'' || c == '-';
}

int main(int argc, char *argv[]) {
  FILE *fp;
  int c;
  int in_word = 0;
  int in_sentence = 0;
  size_t words = 0;
  size_t sentences = 0;

  if (argc != 2) {
    fprintf(stderr, "usage: %s file\n", argv[0]);
    return 1;
  }
  fp = fopen(argv[1], "r");
  if (fp == NULL) {
    return 1;
  }

  while ((c = fgetc(fp)) != EOF) {
    if (is_word_char(c)) {
      if (!in_word) {
        words++;
      }
      in_word = 1;
      in_sentence = 1;
    } else if (c == '.' || c == '?' || c == '!') {
      if (in_sentence) {
        sentences++;
      }
      in_word = 0;
      in_sentence = 0;
    } else if (c == ' ' || c == '\n' || c == ',' || c == ':' || c == ';' ||
               c == '"') {
      in_word = 0;
    } else {
      fprintf(stderr, "%s: invalid character (0x%02X)\n", argv[1],
              (unsigned int)c);
      fclose(fp);
      return 1;
    }
  }
  fclose(fp);
  if (in_sentence) {
    sentences++;
  }

  printf("%s contains:\n\t%zu words and %zu sentences\n", argv[1], words,
         sentences);
  return 0;
}
