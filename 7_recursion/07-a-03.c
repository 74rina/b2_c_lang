#include <stdio.h>

int gcd(int x, int y) {
  if (y == 0) {
    return x;
  }
  return gcd(y, x % y);
}

int main() {
  int num1, num2;
  printf("input two positive numbers: ");
  if (scanf("%d %d", &num1, &num2) != 2) {
    printf("incorrect input\n");
    return 1;
  }

  if (num1 <= 0 || num2 <= 0) {
    printf("must be positive\n");
    return 1;
  }

  printf("gcd(%d, %d) = %d\n", num1, num2,
         gcd((num1 > num2) ? num1 : num2, (num1 > num2) ? num2 : num1));
  return 0;
}