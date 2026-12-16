#include <stdio.h>

int main() {
  FILE *fp = fopen("09-a-02.txt", "w");

  if (fp == NULL) {
    return 1;
  }

  fprintf(fp, "Student ID: \nRina Yoneyama\n");
  fclose(fp);
  return 0;
}
