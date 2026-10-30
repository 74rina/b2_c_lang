#include <math.h>
#include <stdio.h>
#include <stdlib.h>

// 座標
struct vec2 {
  float x;
  float y;
};

// 面積計算
float get_area(struct vec2 a, struct vec2 b) {
  return fabsf(a.y * b.x - a.x * b.y);
}

int main() {
  struct vec2 v1, v2;

  printf("input v1.x v1.y: ");
  if (scanf("%f %f", &v1.x, &v1.y) != 2) {
    printf("incorrect input\n");
    exit(1);
  }

  printf("input v2.x v2.y: ");
  if (scanf("%f %f", &v2.x, &v2.y) != 2) {
    printf("incorrect input\n");
    exit(1);
  }

  printf("area = %f\n", get_area(v1, v2));
}
