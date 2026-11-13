#include <stdio.h>

int T(int l, int m, int n) {
  if (l <= m) {
    return m;
  } else {
    return T(T(l - 1, m, n), T(m - 1, n, l), T(n - 1, l, m));
  }
}

int main() {
  int a, b, c;
  printf("input three integers: ");
  if (scanf("%d %d %d", &a, &b, &c) != 3) {
    printf("incorrect input\n");
    return 1;
  }

  printf("T(%d, %d, %d) = %d\n", a, b, c, T(a, b, c));
}
