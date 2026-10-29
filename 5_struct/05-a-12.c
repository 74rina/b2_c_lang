/* explain why this code is incorrect.

p = (struct point *)malloc(sizeof(struct point))
でメモリを確保し、使用したあと、解放していない。

*/
#include <stdio.h>
#include <stdlib.h>

struct point {
  int x;
  int y;
};

void set_point(int x, int y) {
  struct point *p;

  if ((p = (struct point *)malloc(sizeof(struct point))) == NULL) {
    printf("out of memory\n");
    exit(1);
  }

  p->x = x;
  p->y = y;
}

int main() {
  set_point(1, 3);
  return 0;
}
