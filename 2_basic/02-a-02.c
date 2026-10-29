#include <stdio.h>
#include <stdlib.h>

int main() {
  int a, b;
  float c;

  printf("input a: ");
  scanf("%d", &a);
  printf("input b: ");
  scanf("%d", &b);

  printf("%d + %d = %d\n", a, b, a + b);
  printf("%d - %d = %d\n", a, b, a - b);
  printf("%d * %d = %d\n", a, b, a * b);
  printf("%d / %d = %d\n", a, b, a / b);

  c = (float)a / b;
  printf("%d / %d = %f\n", a, b, c);
  printf("%d %% %d = %d\n", a, b, a % b);

  return 0;
}
