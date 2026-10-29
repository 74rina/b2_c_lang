#include <stdio.h>

int main() {
  int h1, m1, h2, m2;

  printf("input H1 (earlier): ");
  scanf("%d", &h1);
  printf("input M1 (earlier): ");
  scanf("%d", &m1);
  printf("input H2 (later): ");
  scanf("%d", &h2);
  printf("input M2 (later): ");
  scanf("%d", &m2);

  /*
  4:20 - 3:40 = 0:40
  20 - 40 = -20 <0 -> +60
  */

  int kurisagari = 0;
  int h3, m3;

  m3 = m2 - m1;
  if (m3 < 0) {
    m3 += 60;
    kurisagari++;
  }

  h3 = h2 - h1 - kurisagari;

  printf("%02d:%02d\n", h3, m3);
  return 0;
}
