/* explain why this code is incorrect.

struct point *p;
において、pは初期化されておらず、有効なメモリアドレスではない。
p->x, p->y は (-278900240, 1) となっていたが、？の値である。

struct point *q = NULL;
において、q はどのアドレスも指していない状態であるから、
q->x, q->y とするとセグメンテーションフォールトが起こる。

*/
#include <stdio.h>
#include <stdlib.h>

struct point {
  int x;
  int y;
};

void print_point(struct point *p) { printf("(%d, %d)\n", p->x, p->y); }

int main() {
  struct point *p, *q = NULL;

  print_point(p);
  print_point(q);

  return 0;
}
