#include <stdio.h>

int main() {
  int n;
  printf("input n (60 <= n < 100): ");
  scanf("%d", &n);

  if (60 <= n && n < 80) {
    int rem = n - 60;
    if (rem == 0) {
      printf("60\n");
    } else {
      printf("60 + %d\n", rem);
    }
  } else {
    int rem = n - 80;
    if (rem == 0) {
      printf("4 * 20\n");
    } else {
      printf("4 * 20 + %d\n", rem);
    }
  }

  return 0;
}
