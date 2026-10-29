#include <stdbool.h>
#include <stdio.h>

struct Era {
  char *name;
  int start;
  int end;
};

int main() {
  // 2023 -> reiwa 5

  struct Era eras[] = {{"Meiji", 1868, 1912},
                       {"Taisho", 1912, 1926},
                       {"Showa", 1926, 1989},
                       {"Heisei", 1989, 2019},
                       {"Reiwa", 2019, 9999}};

  int idx, year;
  bool printed = false;
  int len = sizeof(eras) / sizeof(eras[0]);
  printf("input era name (0 Meiji, 1 Taisho, 2 Showa, 3 Heisei, 4 Reiwa): ");
  scanf("%d", &idx);
  printf("input year: "); // 元号
  scanf("%d", &year);

  if (idx < 0 || idx >= 5) {
    printf("Era must be 0, 1, 2, 3, 4\n");
    return 0;
  }

  int max_year = eras[idx].end - eras[idx].start + 1;
  if (year < 1 || year > max_year) {
    printf("Incorrect year. %s is from 1 to %d\n", eras[idx].name, max_year);
  } else {
    printf("%s %d is %d\n", eras[idx].name, year, eras[idx].start + year - 1);
  }

  return 0;
}
