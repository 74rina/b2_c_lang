/* explain here why this program is not correct

foo() 内の変数 y はローカルスコープで有効。
foo() を抜ける段階で、メモリ上で y が格納されている部分は無効になる。

よって、p=foo(); により、
pは無効なメモリアドレスになっている。
pが指すところの実体はないので、ダングリング参照になっている。
*/

#include <stdio.h>
#include <stdlib.h>

int *foo(int x) {
  int y = x * 10;
  return &y;
}

int main() {
  int *p;

  p = foo(100);
  printf("*p = %d\n", *p);

  return 0;
}
