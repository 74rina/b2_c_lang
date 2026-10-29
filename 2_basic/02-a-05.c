#include <stdio.h>

int fib(int x) {
  int prev = 0;
  int cur = 1;

  for (int i = 0; i < x; i++) {
    int next = prev + cur;
    prev = cur;
    cur = next;
  }

  return prev;
}

int main() {
  int n;
  printf("input n: ");
  scanf("%d", &n);
  printf("fib(%d) = %d\n", n, fib(n));
}
