#include <stdio.h>

// 1 から n まで整数を順番に出力する
void print_seq(int n) {
  if (n <= 0) {
    return;
  }

  print_seq(n - 1);
  printf("%d ", n);
}

int main() {
  int num;
  printf("input a positive number: ");
  if (scanf("%d", &num) != 1) {
    printf("incorrect input\n");
    return 1;
  }

  if (num <= 0) {
    printf("must be positive\n");
    return 1;
  }

  print_seq(num);
  printf("\n");
}
