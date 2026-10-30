#include <stdio.h>
#include <stdlib.h>

struct mydate {
  int year;
  int month;
  int date;
};

void printdate(struct mydate date) {
  // month validation
  if (date.month < 1 || date.month > 12) {
    printf("invalid month\n");
    return;
  }

  // date validation
  if (date.date < 1 || date.date > 31) {
    printf("invalid date\n");
    return;
  }

  printf("%04d/%02d/%2d\n", date.year, date.month, date.date);
}

int main(void) {
  printf("input year month date: ");
  struct mydate date;
  if (scanf("%d %d %d", &date.year, &date.month, &date.date) != 3) {
    printf("incorrect input\n");
    exit(1);
  }
  printdate(date);
}