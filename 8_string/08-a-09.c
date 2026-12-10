#include <stdio.h>

int main() {
  char answer;

  printf("Please help me! [y/n] ");
  if (scanf(" %c", &answer) != 1) {
    return 1;
  }

  switch (answer) {
  case 'y':
  case 'Y':
    printf("Thank you!\n");
    break;
  case 'n':
  case 'N':
    printf("Huh?\n");
    break;
  default:
    printf("Yes or no!\n");
    break;
  }
}
