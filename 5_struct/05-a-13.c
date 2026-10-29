/* explain why this code is incorrect.

事前に q = p により、q と p はメモリ上で同じ場所を指している。
free(p); したあとに q のメンバ変数（pのものと同じ）にアクセスしているので、
Use After Free が発生している。

出力は、
p: (10, 5)
q: (2, 0)
であった。Macのメモリアロケータが、解放された領域を再利用するよう
最適化されていて、無関係な値が出力されたと思われる。

*/
#include <stdio.h>
#include <stdlib.h>

struct point {
  int x;
  int y;
};

void print_point(struct point *p) {
  if (p != NULL)
    printf("(%d, %d)\n", p->x, p->y);
  else
    printf("no point\n");
}

int main() {
  struct point *p, *q;

  p = (struct point *)malloc(sizeof(struct point));
  p->x = 10;
  p->y = 5;
  q = p;

  print_point(p);
  free(p);
  print_point(q);

  return 0;
}
