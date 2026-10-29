#include <stdio.h>
#include <stdlib.h>
/*
write down the answer here.

for (i = 0; i < 10; i++)
    x += 0.1;
このループを経て、xは x=1.0になるはずである。

しかし、float型である 0.1 は浮動小数点数で、内部で 0.100000000000000005...
のように 誤差を含んでおり、それを10回加算した結果は正しく 1.0
にはならず、1.0000000000000001... のような値になる。

よって、終盤の条件分岐で else に入り、???? が出力される。
*/
int main() {
  int i;
  float x = 0.0;

  for (i = 0; i < 10; i++)
    x += 0.1;
  printf("x = %f\n", x);

  if (x == 1.0) {
    printf("OK!\n");
  } else {
    printf("????\n");
  }

  return 0;
}
