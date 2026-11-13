#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define N 8

int board[N];
int cnt = 0;

void print_board() {
  printf("solution = %d: \n", ++cnt);

  for (int row = 0; row < N; row++) {
    for (int col = 0; col < N; col++) {
      if (board[col] == row) {
        printf("Q ");
      } else {
        printf(". ");
      }
    }
    printf("\n");
  }
  printf("\n");
}

// 互いに取られないように（縦・横・斜めにQがいないように）置けるか
bool can_place(int col, int row) {
  for (int i = col + 1; i < N; i++) {
    // 横方向にいる
    if (board[i] == row)
      return false;

    // 斜め方向にいる
    if (abs(board[i] - row) == abs(i - col)) {
      return 0;
    }
  }
  return true;
}

// 各列の何行目にクイーンを置くのかを記録する
void solve_queen(int col) {
  if (col == -1) {
    print_board();
    return;
  }

  for (int row = 0; row < N; row++) {
    if (can_place(col, row)) {
      board[col] = row;
      solve_queen(col - 1);
    }
  }
}

int main() { solve_queen(N - 1); }
