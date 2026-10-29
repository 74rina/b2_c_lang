#include <stdbool.h>
#include <stdio.h>

int main(void) {
  // 多バイト長の例:
  int n = 0x12345678;
  unsigned char *p = (unsigned char *)&n;

  if (*p == '8') {
    printf("little endian\n");
  } else {
    printf("big endian\n");
  }
}