#include <stdio.h>

int main() {
  int year, month, day;
  printf("input year: ");
  scanf("%d", &year);
  printf("input month: ");
  scanf("%d", &month);
  printf("input day: ");
  scanf("%d", &day);

  if (month == 1 || month == 2) {
    month += 12;
    year -= 1;
  }

  int yy = year % 100;
  int cc = (int)year / 100;

  // ツェラーの公式
  int h = (day + (26 * (month + 1)) / 10 + yy + yy / 4 + cc / 4 - 2 * cc) % 7;
  h = (h + 7) % 7;
  h = (h + 6) % 7;

  printf("h=%d\n", h);
}
