#include <stdio.h>
#include <string.h>

#define BUF_SIZE 256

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

size_t my_strlen(char *s) {
  size_t step = 0;

  while (*s != '\0') {
    s++;
    step++;
  }
  return step;
}

size_t my_strcmp(const char *a, const char *b) {
  while (*a != '\0' && *b != '\0') {
    if (*a != *b) {
      return 0;
    }
    a++;
    b++;
  }

  if (*a == '\0' && *b == '\0') {
    return 1;
  } else {
    return 0;
  }
}

int main() {
  char a[BUF_SIZE];
  char b[BUF_SIZE];

  printf("input 1st string: ");
  if (fgets(a, BUF_SIZE, stdin) != NULL) {
    chop(a);
  }

  printf("input 2nd string: ");
  if (fgets(b, BUF_SIZE, stdin) != NULL) {
    chop(b);
  }

  printf("1st len: strlen == %lu, my_strlen == %lu\n", strlen(a), my_strlen(a));
  printf("2nd len: strlen == %lu, my_strlen == %lu\n", strlen(b), my_strlen(b));

  if (my_strcmp(a, b)) {
    printf("%s == %s\n", a, b);
  } else {
    printf("%s != %s\n", a, b);
  }
}