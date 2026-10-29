#include <stdbool.h>
#include <stdio.h>

#define START 4
#define END 100

int main(void) {
  // エラトステネスの篩で is_prime[] を初期化
  bool is_prime[END + 1];
  for (int i = 0; i <= END; i++) {
    is_prime[i] = true;
  }
  is_prime[0] = false;
  is_prime[1] = false;

  for (int i = 2; i * i <= END; i++) {
    if (is_prime[i]) {
      for (int j = i * i; j <= END; j += i) {
        is_prime[j] = false;
      }
    }
  }

  // num = a + b (a,b:素数)
  for (int num = START; num <= END; num += 2) {
    printf("%d ", num);
    for (int a = 2; a <= num / 2; a++) {
      int b = num - a;
      if (is_prime[a] && is_prime[b]) {
        printf("= %d + %d ", a, b);
      }
    }
    printf("\n");
  }
  return 0;
}
