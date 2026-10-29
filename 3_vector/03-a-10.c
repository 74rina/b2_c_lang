#include <stdio.h>

#define H 6
#define W 5

typedef struct {
  int x;
  int y;
} loc;

int path[H][W] = {
    {1, 1, 1, 1, 1}, {1, 1, 0, 1, 1}, {1, 0, 0, 0, 1},
    {1, 1, 1, 0, 1}, {1, 0, 0, 0, 1}, {1, 1, 2, 1, 1},
};

char map[3] = {'.', '=', '*'};

loc move(loc cur, int num) {
  loc nxt = cur;

  if (num == 4) {
    nxt.x -= 1;
  } else if (num == 6) {
    nxt.x += 1;
  } else if (num == 8) {
    nxt.y -= 1;
  } else if (num == 5) {
    nxt.y += 1;
  }

  return nxt;
}

void print_path(loc cur) {
  for (int i = 1; i < H; i++) {
    for (int j = 0; j < W; j++) {
      if (cur.x == j && cur.y == i) {
        printf("o");
      } else {
        printf("%c", map[path[i][j]]);
      }
    }
    printf("\n");
  }
  return;
}

int main(void) {
  loc cur = {2, 1};
  print_path(cur);

  for (;;) {
    int num;
    scanf("%d", &num);
    loc nxt = move(cur, num);

    if (path[nxt.y][nxt.x] != 1) {
      cur = nxt;
    }
    print_path(cur);
    if (path[nxt.y][nxt.x] == 2) {
      printf("GOAL!\n");
      return 0;
    }
  }
}
