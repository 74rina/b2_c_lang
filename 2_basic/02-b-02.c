#include <stdio.h>

int main() {
  int a, b;

  printf("input a: ");
  scanf("%d", &a);
  printf("input b: ");
  scanf("%d", &b);

  int shou = a / b;
  int amari = a % b;

  // c... 小数点以下切り捨て
  printf("C style:\n");
  printf("%d / %d = %d\n", a, b, shou);
  printf("%d %% %d = %d\n", a, b, amari);

  // python... 負の方向に丸める
  printf("python style:\n");
  if (amari != 0 && a * b < 0) {
    shou -= 1;
  }
  amari = a - b * shou;
  printf("%d / %d = %d\n", a, b, shou);
  printf("%d %% %d = %d\n", a, b, amari);

  return 0;
}
