#include <stdio.h>

int ackermann(int m, int n) {
  if (m == 0) {
    return n + 1;
  }
  if (n == 0) {
    return ackermann(m - 1, 1);
  }
  return ackermann(m - 1, ackermann(m, n - 1));
}

int main() {
  int a, b;
  printf("input two non-negative numbers: ");
  if (scanf("%d %d", &a, &b) != 2) {
    printf("incorrect input\n");
    return 1;
  }

  if (a < 0 || b < 0) {
    printf("must be non-negative\n");
    return 1;
  }

  printf("ackermann(%d, %d) = %d\n", a, b, ackermann(a, b));
}