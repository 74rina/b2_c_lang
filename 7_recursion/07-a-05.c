#include <stdio.h>

static int step = 0;

// フィボナッチ数列のメモ
int memo[45] = {0};

// フィボナッチ数列の第 n 項を求める
int fib(int n) {
  if (n == 0)
    return 1;
  if (n == 1)
    return 1;

  if (memo[n] == 0)
    memo[n] = fib(n - 1) + fib(n - 2);

  return memo[n];
}

int main() {
  int num;
  printf("input a non-negative number: ");
  if (scanf("%d", &num) != 1) {
    printf("incorrect input\n");
    return 1;
  }

  if (num < 0) {
    printf("must be non-negative\n");
    return 1;
  }

  printf("fib(%d) = %d\n", num, fib(num));
}