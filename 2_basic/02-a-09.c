#include <stdio.h>

int main() {
  // 1 oz = 28.3g
  float oz, gg;
  printf("input (oz): ");
  scanf("%f", &oz);

  gg = oz * 28.3;
  if (gg >= 1000) {
    printf("%foz is %fKg\n", oz, gg / 1000);
  } else {
    printf("%foz is %fg\n", oz, gg);
  }
  return 0;
}
