#include <stdio.h>

int main(void) {
  int n;
  int nums[100];

  printf("input # (1-100) of numbers: ");
  scanf("%d", &n);

  if (n < 1 || n > 100) {
    printf("n (%d) should be 1..100\n", n);
    return 0;
  }

  for (int i = 0; i < n; i++) {
    printf("input a[%d]: ", i);
    scanf("%d", &nums[i]);
  }

  int max = nums[0], min = nums[0];
  double sum = 0.0;
  for (int i = 0; i < n; i++) {
    if (max < nums[i]) {
      max = nums[i];
    }
    if (min > nums[i]) {
      min = nums[i];
    }
    sum += nums[i];
  }

  printf("min = %d, max = %d, ave = %f\n", min, max, sum / n);
  for (int i = 0; i < n; i++) {
    printf("a[%d] = %d\n", i, nums[i]);
  }

  return 0;
}
