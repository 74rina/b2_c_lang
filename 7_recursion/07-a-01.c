#include <stdio.h>

// n から 1 まで整数を順番に出力する
void print_seq(int step) {
  if (step <= 0) {
    return;
  }

  printf("%d ", step);
  print_seq(step - 1);
}

int main() {
  int num;
  printf("input a positive number: ");
  if (scanf("%d", &num) != 1) {
    printf("incorrect input\n");
    return 1;
  }

  print_seq(num);
  printf("\n");
  return 0;
}