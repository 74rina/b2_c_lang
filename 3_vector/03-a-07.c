#include <stdio.h>

#define TEXT_LEN 14
char plain_text[TEXT_LEN] = {'k', 'e', 'i', 'o', 'u', 'n', 'i',
                             'v', 'e', 'r', 's', 'i', 't', 'y'};

int main(void) {
  int shift;

  printf("input key [1-25]: ");
  scanf("%d", &shift);

  if (shift < 1 || shift > 25) {
    printf("key should be 1-25\n");
    return 0;
  }

  for (int i = 0; i < TEXT_LEN; i++) {
    plain_text[i] = (plain_text[i] - 'a' + shift) % 26 + 'a';
    printf("%c", plain_text[i]);
  }
  printf("\n");
  return 0;
}
