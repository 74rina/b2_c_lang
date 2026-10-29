#include <stdio.h>

struct mydate {
  int year;
  int month;
  int date;
} mydate;

struct vec3 {
  int x;
  int y;
  int z;
} vec3;

int main() {
  printf("char %lu byte\n", sizeof(char));
  printf("int %lu byte\n", sizeof(int));
  printf("float %lu byte\n", sizeof(float));
  printf("struct mydate %lu byte\n", sizeof(mydate));
  printf("struct vec3 %lu byte\n", sizeof(vec3));
}