#include <stdio.h>
#include <stdlib.h>

void read_array(int *array_p, int n) {
  printf("input %d integers: ", n);

  for (int i = 0; i < n; i++) {
    int num;
    if (scanf("%d", &num) != 1) {
      printf("incorrect input\n");
      exit(1);
    }
    *array_p = num;
    array_p++;
  }
}

void print_array(int *array_p, int n) {
  for (int i = 0; i < n; i++) {
    printf("%d ", *array_p);
    array_p++;
  }
  printf("\n");
}

void dec_array(int *array_p, int n) {
  for (int i = 0; i < n; i++) {
    (*array_p)--;
    array_p++;
  }
}

int main(void) {
  int nums1[5], nums2[3];

  read_array(nums1, 5);
  print_array(nums1, 5);
  dec_array(nums1, 5);
  print_array(nums1, 5);

  read_array(nums2, 3);
  print_array(nums2, 3);
  dec_array(nums2, 3);
  print_array(nums2, 3);
}