#include <stdio.h>

int main(void) {
  int nums[5][3] = {
      {2, 3, 5}, {6, 8, 11}, {-5, 2, -3}, {7, 7, 14}, {-2, -6, 8},
  };

  char ans;
  for (int i = 0; i < 5; i++) {
    if (nums[i][0] + nums[i][1] == nums[i][2]) {
      ans = 'O';
    } else {
      ans = 'X';
    }
    printf("%c %d. %d + %d = %d\n", ans, i + 1, nums[i][0], nums[i][1],
           nums[i][2]);
  }
  return 0;
}
