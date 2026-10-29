#include <stdio.h>
#include <stdlib.h>

struct point {
  int a;
  int b;
  int c;
} point;

int main() {
  struct point *p;

  p = (struct point *)malloc(sizeof(point));
  if (p == NULL) {
    printf("malloc failed\n");
    exit(1);
  }

  printf("input p.x p.y p.z: ");
  if (scanf("%d %d %d", &p->a, &p->b, &p->c) != 3) {
    printf("incorrect input\n");
    exit(1);
  }

  printf("%d + %d + %d = %d\n", p->a, p->b, p->c, p->a + p->b + p->c);

  free(p);
}