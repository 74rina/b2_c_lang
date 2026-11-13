#include <stdio.h>

static int times = 1;
static float res = 0;

// aをn回かける
float power(int a, int n) {
  if (n == 0)
    return 1.0f;

  float half = power(a, n / 2);

  if (n % 2 == 0) {
    return half * half;
  } else {
    return a * half * half;
  }
}

int main() {
  int a, b;
  printf("input two positive numbers: ");
  if (scanf("%d %d", &a, &b) != 2) {
    printf("incorrect input\n");
    return 1;
  }

  if (a <= 0 || b <= 0) {
    printf("must be positive\n");
    return 1;
  }

  printf("%d^%d = %f\n", a, b, power(a, b));
}