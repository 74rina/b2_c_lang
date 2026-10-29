#include <stdio.h>

#define N 5

int main(void) {
  printf("input 5 numbers...\n");
  int nums[5];

  for (int i = 0; i < N; i++) {
    printf("input a[%d]: ", i);
    scanf("%d", &nums[i]);
  }

  for (int i = 0; i < N; i++) {
    printf("%d ", nums[N - 1 - i]);
  }
  printf("\n");

  return 0;
}
