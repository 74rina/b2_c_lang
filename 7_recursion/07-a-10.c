
#include <stdio.h>

int isEven(int n);
int isOdd(int n);

int isEven(int n) {
  if (n == 0) {
    return 1;
  }
  if (n > 0)
    return isOdd(n - 1);
  if (n < 0)
    return isOdd(n + 1);
}

int isOdd(int n) {
  if (n == 0)
    return 0;
  if (n > 0)
    return isEven(n - 1);
  if (n < 0)
    return isEven(n + 1);
}

int main(void) {
  int n;
  printf("input an integer: ");
  if (scanf("%d", &n) != 1) {
    printf("incorrect input\n");
    return 1;
  }

  if (isEven(n)) {
    printf("%d is even\n", n);
  } else {
    printf("%d is odd\n", n);
  }
}
