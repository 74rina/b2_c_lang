#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define N 10

int minimum_step(int board[N][N], int best[N][N], int H, int W, int cur_h,
                 int cur_w, int steps) {
  // 範囲外
  if (cur_h < 0 || cur_h >= H || cur_w < 0 || cur_w >= W)
    return INT_MAX;

  // 壁
  if (board[cur_h][cur_w] == 1)
    return INT_MAX;

  // ゴール
  if (board[cur_h][cur_w] == 3)
    return steps;

  // すでに短い回数で辿り着いてる
  if (steps >= best[cur_h][cur_w])
    return INT_MAX;

  best[cur_h][cur_w] = steps;
  int dh[] = {-1, 1, 0, 0};
  int dw[] = {0, 0, -1, 1};
  int res = INT_MAX;

  for (int i = 0; i < 4; i++) {
    int next = minimum_step(board, best, H, W, cur_h + dh[i], cur_w + dw[i],
                            steps + 1);

    if (next < res)
      res = next;
  }
  return res;
}

int main() {
  int H, W;
  scanf("%d %d", &H, &W);

  int board[N][N];
  int best[N][N];
  int start_h = -1;
  int start_w = -1;

  for (int i = 0; i < H; i++) {
    for (int j = 0; j < W; j++) {
      scanf("%1d", &board[i][j]);
      best[i][j] = INT_MAX;

      if (board[i][j] == 2) {
        start_h = i;
        start_w = j;
      }
    }
  }

  int steps = minimum_step(board, best, H, W, start_h, start_w, 0);

  if (steps != INT_MAX) {
    printf("minimum move count = %d\n", steps);
  } else {
    printf("goal is unreachable\n");
  }
}