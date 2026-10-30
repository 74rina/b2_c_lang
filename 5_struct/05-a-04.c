#include <math.h>
#include <stdio.h>
#include <stdlib.h>

struct circle {
  int x;
  int y;
  int r;
};

int circle_intersect(struct circle *c1, struct circle *c2) {
  // 2円の中心間距離と半径の和・差の大小比較
  float center_dist = sqrt(pow(c2->x - c1->x, 2) + pow(c2->y - c1->y, 2));
  float sum_radius = (float)(c1->r + c2->r);
  float diff_radius = (float)abs(c1->r - c2->r);

  if (center_dist == sum_radius || center_dist == diff_radius) {
    return 1;
  } else if (center_dist < sum_radius && center_dist > diff_radius) {
    return 2;
  } else {
    return 0;
  }
}

int main() {
  struct circle c1, c2;

  printf("input c1.x c1.y c1.r: ");
  if (scanf("%d %d %d", &c1.x, &c1.y, &c1.r) != 3) {
    printf("incorrect input\n");
    exit(1);
  }

  printf("input c2.x c2.y c2.r: ");
  if (scanf("%d %d %d", &c2.x, &c2.y, &c2.r) != 3) {
    printf("incorrect input\n");
    exit(1);
  }

  printf("# of intersections = %d\n", circle_intersect(&c1, &c2));
}
