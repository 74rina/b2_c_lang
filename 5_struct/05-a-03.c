#include <stdio.h>
#include <stdlib.h>

// 座標
struct vec3 {
  int x;
  int y;
  int z;
};

// 体積計算
float get_volume(struct vec3 a, struct vec3 b, struct vec3 c) {
  return (a.x * (b.y * c.z - b.z * c.y) - a.y * (b.x * c.z - b.z * c.x) +
          a.z * (b.x * c.y - b.y * c.x)) /
         6.0;
}

int main() {
  struct vec3 v1, v2, v3;

  printf("input v1.x v1.y v1.z: ");
  if (scanf("%d %d %d", &v1.x, &v1.y, &v1.z) != 3) {
    printf("incorrect input\n");
    exit(1);
  }

  printf("input v2.x v2.y v2.z: ");
  if (scanf("%d %d %d", &v2.x, &v2.y, &v2.z) != 3) {
    printf("incorrect input\n");
    exit(1);
  }

  printf("input v3.x v3.y v3.z: ");
  if (scanf("%d %d %d", &v3.x, &v3.y, &v3.z) != 3) {
    printf("incorrect input\n");
    exit(1);
  }

  printf("volume = %f\n", get_volume(v1, v2, v3));
}