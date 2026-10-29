#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 5

typedef struct {
  int x;
  int y;
} loc;

// 地図を表示するモジュール
void print_map(char map[N + 1][N + 1]) {
  for (int i = 1; i < N + 1; i++) {
    for (int j = 1; j < N + 1; j++) {
      printf("%c", map[i][j]);
    }
    printf("\n");
  }
}

int main(void) {
  char map[N + 1][N + 1];
  for (int i = 0; i < N + 1; i++) {
    for (int j = 0; j < N + 1; j++) {
      map[i][j] = 'O';
    }
  }
  print_map(map);

  // 宝の場所を設定
  srand((unsigned)time(NULL));
  loc target = {rand() % N + 1, rand() % N + 1};

  for (;;) {
    loc dig;
    printf("Where to dig?\n");
    printf("row [1-5]: ");
    if (scanf("%d", &dig.y) != 1) {
      printf("invalid input\n");
      return 1;
    }
    printf("col [1-5]: ");
    if (scanf("%d", &dig.x) != 1) {
      printf("invalid input\n");
      return 1;
    }

    // 入力バリデーション
    if (dig.x < 1 || dig.x > N || dig.y < 1 || dig.y > N) {
      printf("invalid input\n");
      continue;
    }

    // メッセージを出力
    if (dig.x == target.x && dig.y == target.y) {
      map[dig.y][dig.x] = '*';
      print_map(map);
      printf("treasure found!!\n");
      return 0;
    } else {
      map[dig.y][dig.x] = 'X';
      print_map(map);

      if (abs(dig.x - target.x) <= 1 && abs(dig.y - target.y) <= 1) {
        printf("treasure nearby!!\n");
      }
    }
  }
}
