#define _POSIX_C_SOURCE 200809L

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#define DEFAULT_FNAME "sample-text-1.txt"
#define MAX_TARGET 256

char *read_document(const char *, size_t *);
void free_document(char *);
void highlight_word(const char *, const char *, const char *);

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

// 各文字が検索語の右端から何文字離れているかを記録する
void make_skip_table(char *target, size_t len, size_t *skip) {
  for (size_t i = 0; i <= UCHAR_MAX; i++) {
    skip[i] = len;
  }
  for (size_t i = 0; i < len; i++) {
    skip[(unsigned char)target[i]] = len - i - 1;
  }
}

char *search_string(char *dptr, size_t doc_size, char *tptr,
                    size_t target_len, size_t *skip) {
  if (target_len == 0) {
    return dptr;
  }
  if (target_len > doc_size) {
    return NULL;
  }

  size_t pos = 0;
  while (pos <= doc_size - target_len) {
    // 検索語を右端から比較する
    size_t j = target_len;
    while (j > 0 && dptr[pos + j - 1] == tptr[j - 1]) {
      j--;
    }
    if (j == 0) {
      return dptr + pos;
    }

    size_t matched = target_len - j;
    size_t distance = skip[(unsigned char)dptr[pos + j - 1]];
    if (distance > matched) {
      pos += distance - matched;
    } else {
      // 巻き戻らないように、最低でも1文字進める
      pos++;
    }
  }
  return NULL;
}

int your_main(char *document, size_t doc_size) {
  char target[MAX_TARGET];

  printf("search? ");
  if (fgets(target, sizeof(target), stdin) == NULL) {
    return 0;
  }
  chop(target);

  size_t target_len = strlen(target);
  if (target_len == 0) {
    return 0;
  }

  size_t skip[UCHAR_MAX + 1];
  make_skip_table(target, target_len, skip);

  char *dptr = document;
  while ((dptr = search_string(dptr, doc_size - (size_t)(dptr - document),
                               target, target_len, skip)) != NULL) {
    highlight_word(document, dptr, target);
    // 重なって出現する検索語も見つける
    dptr++;
  }
  return 0;
}

int main(int argc, char *argv[]) {
  char *fname = DEFAULT_FNAME;
  if (argc > 1) {
    fname = argv[argc - 1];
  }

  size_t doc_size;
  char *document = read_document(fname, &doc_size);
  int ret_code = your_main(document, doc_size);
  free_document(document);

  return ret_code;
}

char *read_document(const char *fname, size_t *n) {
  FILE *fp;
  struct stat stat_buf;
  size_t file_size;
  char *buf;

  if ((fp = fopen(fname, "r")) == NULL) {
    perror(fname);
    exit(1);
  }
  if ((fstat(fileno(fp), &stat_buf) == -1)) {
    perror(fname);
    exit(1);
  }
  file_size = stat_buf.st_size;
  if ((buf = (char *)malloc(file_size + 1)) == NULL) {
    fprintf(stderr, "out of memory\n");
    exit(1);
  }
  if ((*n = fread(buf, sizeof(char), file_size, fp)) != file_size) {
    if (ferror(fp)) {
      perror(fname);
      exit(1);
    }
  }
  fclose(fp);
  buf[*n] = '\0';

  return buf;
}

void free_document(char *buf) {
  free(buf);
}

void highlight_word(const char *document, const char *dptr, const char *target) {
  const char *p;

  p = dptr - document < 20 ? document : dptr - 20;
  while (p < dptr) printf("%c", *p++);
  while (p < dptr + strlen(target))
    printf("\x1b[4m\x1b[31m%c\x1b[0m\x1b[39m", *p++);
  while (*p != '\0' && p < dptr + strlen(target) + 20)
    printf("%c", *p++);
  putchar('\n');
}
