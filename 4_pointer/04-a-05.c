#include <stdio.h>
#include <stdlib.h>

int scanf_int() {
  int num;
  if (scanf("%d", &num) != 1) {
    printf("incorrect input\n");
    exit(1);
  }
  return num;
}

float scanf_float() {
  float num;
  if (scanf("%f", &num) != 1) {
    printf("incorrect input\n");
    exit(1);
  }
  return num;
}

int main() {
  printf("input int: ");
  int x = scanf_int();
  printf("read: %d\n", x);

  printf("input float: ");
  float y = scanf_float();
  printf("read: %f\n", y);
}