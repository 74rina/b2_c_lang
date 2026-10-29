#include <stdio.h>

int main(void) {
  float num;
  char unit;

  printf("input oz (o) or gram (g): ");
  scanf("%f%c", &num, &unit);

  if (unit == 'o') {
    printf("%foz is %fg\n", num, num * 28.3f);
  } else if (unit == 'g') {
    printf("%fg is %foz\n", num, num / 28.3f);
  } else {
    printf("incorrect unit\n");
  }
  return 0;
}
