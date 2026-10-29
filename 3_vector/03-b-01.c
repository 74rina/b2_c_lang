#include <stdio.h>

char dates[7] = {'S', 'M', 'T', 'W', 'T', 'F', 'S'};

//
// ヘルパー関数
//
int get_start(char style) {
  if (style == 'A')
    return 0;
  if (style == 'E')
    return 1;
  if (style == 'I')
    return 5;
  return -1;
}

int get_start_date(int year, int month) {
  if (month <= 2) {
    year--;
    month += 12;
  }

  int K = year % 100;
  int J = year / 100;
  int h = (1 + 13 * (month + 1) / 5 + K + K / 4 + J / 4 + 5 * J) % 7;
  return (h + 6) % 7;
}

int is_leap_year(int year) {
  if (year % 400 == 0)
    return 1;
  if (year % 100 == 0)
    return 0;
  if (year % 4 == 0)
    return 1;
  return 0;
}

int get_days(int year, int month) {
  int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  if (month == 2 && is_leap_year(year)) {
    return 29;
  }
  return days[month - 1];
}

// 出力モジュール1: 曜日インデックスの表示
void print_idx(char style) {
  int start = get_start(style);
  for (int i = 0; i < 7; i++) {
    printf("%2c ", dates[(start + i) % 7]);
  }
  printf("\n");
}

// 出力モジュール2: カレンダー表示
void print_dates(char style, int year, int month) {
  int start = get_start(style);
  int start_date = get_start_date(year, month);
  int days = get_days(year, month);

  int offset = (start_date - start + 7) % 7;
  for (int i = 0; i < offset; i++) {
    printf("   ");
  }

  for (int day = 1; day <= days; day++) {
    printf("%2d ", day);
    if ((offset + day) % 7 == 0) {
      printf("\n");
    }
  }

  if ((offset + days) % 7 != 0) {
    printf("\n");
  }
}

int main(void) {
  char style;
  int year, month;

  printf("style [AEI]: ");
  if (scanf(" %c", &style) != 1) {
    printf("invalid input\n");
    return 1;
  }
  printf("input year & month: ");
  if (scanf("%d %d", &year, &month) != 2) {
    printf("invalid input\n");
    return 1;
  }

  // 入力バリデーション
  if (get_start(style) == -1 || year < 1 || month < 1 || month > 12) {
    printf("invalid input\n");
    return 1;
  }

  printf("%d %d\n", year, month);
  print_idx(style);
  print_dates(style, year, month);

  return 0;
}
