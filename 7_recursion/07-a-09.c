#include <stdio.h>
#include <stdlib.h>

// 0 から cur までの最小コスト
long long walk(int heights[], int cur, long long memo[]) {
  if (cur == 0)
    return 0;

  if (cur == 1)
    return abs(heights[1] - heights[0]);

  if (memo[cur] == -1) {
    long long prev =
        walk(heights, cur - 1, memo) + abs(heights[cur] - heights[cur - 1]);
    long long pprev =
        walk(heights, cur - 2, memo) + abs(heights[cur] - heights[cur - 2]);
    memo[cur] = (prev < pprev) ? prev : pprev;
  }

  return memo[cur];
}

int main() {
  int stands;
  printf("input # of stands: ");
  if (scanf("%d", &stands) != 1 || stands <= 0) {
    printf("incorrect input\n");
    return 1;
  }

  int heights[stands];
  long long memo[stands];
  for (int i = 0; i < stands; i++) {
    memo[i] = -1;
    if (scanf("%d", &heights[i]) != 1) {
      printf("incorrect input\n");
      return 1;
    }
  }

  printf("minimum cost is %lld\n", walk(heights, stands - 1, memo));
}
