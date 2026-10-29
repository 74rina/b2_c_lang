#include <stdbool.h>
#include <stdio.h>

#define N 100

int main(void) {
  bool is_prime[N + 1];
  for (int i = 0; i <= N; i++) {
    is_prime[i] = true;
  }
  is_prime[0] = false;
  is_prime[1] = false;

  for (int i = 2; i * i <= N; i++) {
    if (is_prime[i]) {
      for (int j = i * i; j <= N; j += i) {
        is_prime[j] = false;
      }
    }
  }

  for (int i = 2; i <= N; i++) {
    if (is_prime[i]) {
      printf("%d ", i);
    }
  }
  printf("\n");
  return 0;
}
