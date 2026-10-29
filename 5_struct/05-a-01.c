#include <stdio.h>
#include <stdlib.h>

struct mydate {
  int year;
  int month;
  int date;
};

void printdate(struct mydate date) {
  printf("%04d/%02d/%02d\n", date.year, date.month, date.date);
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