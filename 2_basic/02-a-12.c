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

  int year;
  bool printed = false;
  int len = sizeof(eras) / sizeof(eras[0]);
  printf("input year: ");
  scanf("%d", &year);

  if (year < 1868) {
    printf("year must be greater than or equal to 1868\n");
    return 0;
  }

  for (int i = 0; i < len; i++) {
    if (eras[i].start <= year && year <= eras[i].end) {
      if (printed) {
        printf(", ");
      }
      printf("%s %d", eras[i].name, year - eras[i].start + 1);
      printed = true;
    }
  }
  printf("\n");
  return 0;
}
