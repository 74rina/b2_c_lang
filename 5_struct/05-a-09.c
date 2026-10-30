/* explain why this code is incorrect.

struct point *p;
において、pは初期化されておらず、有効なメモリアドレスではない。
pのメンバ変数にアクセスすることは未定義動作となり、無関係な値が出力される。

struct point *q = NULL;
において、q はどのアドレスも指していない状態であるから、
qのメンバ変数にアクセスするとセグメンテーションフォールトが起こる。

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
