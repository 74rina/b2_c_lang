/* explain here why this program is not correct

int *q;
によって、ポインタ変数qは宣言されたが、
qがメモリのどの領域を指すかは未定義である。

 */

#include <stdio.h>
#include <stdlib.h>

void pointer_assign(int *p, int x) { *p = x; }

int main() {
  int *q;
  pointer_assign(q, 100);

  return 0;
}
