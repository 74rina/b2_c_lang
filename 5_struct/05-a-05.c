#include <stdio.h>
#include <stdlib.h>

struct point {
  int x;
  int y;
};

// 2点 p1, p2 を通る直線の式
void print_line(struct point *p1, struct point *p2) {
  if (p1->x == p2->x && p1->y == p2->y) {
    printf("the same point...\n");
  } else {
    float a = p1->y - p2->y;
    float b = p2->x - p1->x;
    float c = p1->x * p2->y - p2->x * p1->y;

    // a = 1 とする
    if (a != 0) {
      b /= a;
      c /= a;
      a = 1;
    } else {
      c /= b;
      b = 1;
    }

    // x + by + c = 0
    if (a != 0)
      printf("x");
    if (b != 0) {
      if (a != 0 && b > 0)
        printf("+");
      if (b == -1)
        printf("-");
      else if (b != 1)
        printf("%f", b);
      printf("y");
    }
    if (c != 0)
      printf("%+f", c);
    printf("=0\n");
  }
}

int main() {
  struct point p1, p2;

  printf("input p1.x p1.y:");
  if (scanf("%d %d", &p1.x, &p1.y) != 2) {
    printf("incorrect input\n");
    exit(1);
  }

  printf("input p2.x p2.y:");
  if (scanf("%d %d", &p2.x, &p2.y) != 2) {
    printf("incorrect input\n");
    exit(1);
  }

  print_line(&p1, &p2);
}
