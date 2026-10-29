#include <stdbool.h>
#include <stdio.h>

int main() {
  int by, bm, bd, y, m, d;
  bool major = false;

  printf("input birth year: ");
  scanf("%d", &by);
  printf("input birth month: ");
  scanf("%d", &bm);
  printf("input birth day: ");
  scanf("%d", &bd);
  printf("input year: ");
  scanf("%d", &y);
  printf("input month: ");
  scanf("%d", &m);
  printf("input day: ");
  scanf("%d", &d);

  // 成人年齢
  int adult_age = (y < 2022 || (y == 2022 && m < 4)) ? 20 : 18;

  if (y - by >= adult_age) {
    major = true;
  }

  if (major) {
    printf("legally adult\n");
  } else {
    printf("legally not adult\n");
  }

  return 0;
}
