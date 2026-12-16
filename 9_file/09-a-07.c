#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
  FILE *fp;
  char line[1024], pref[16];
  long population[2][21] = {{0}};
  int found[2] = {0};
  int i, sex;
  long j, width = 0;

  if (argc != 2) {
    fprintf(stderr, "usage: %s pref\n", argv[0]);
    return 1;
  }

  fp = fopen("09-a-07.csv", "r");
  if (fp == NULL) {
    return 1;
  }

  while (fgets(line, sizeof(line), fp) != NULL) {
    char *p = line;
    char *end;
    char gender;
    int offset = 0;

    if (strncmp(p, "\xef\xbb\xbf", 3) == 0) {
      p += 3;
    }
    sscanf(p, "%15[^,\n],%c,%n", pref, &gender, &offset);
    if (offset == 0 || (gender != 'M' && gender != 'F')) {
      fclose(fp);
      return 1;
    }
    if (strcmp(pref, argv[1]) != 0) {
      continue;
    }
    sex = gender == 'M' ? 0 : 1;
    p += offset;

    for (i = 0; i < 21; i++) {
      population[sex][i] = strtol(p, &end, 10);
      if (p == end) {
        fclose(fp);
        return 1;
      }
      if (i < 20) {
        p = end + strcspn(end, ",");
        if (*p != ',') {
          fclose(fp);
          return 1;
        }
        p++;
      }
    }
    found[sex] = 1;
  }

  fclose(fp);
  if (!found[0] || !found[1]) {
    fprintf(stderr, "unknown pref (%s)\n", argv[1]);
    return 1;
  }

  for (i = 0; i < 21; i++) {
    if (population[0][i] / 10000 > width) {
      width = population[0][i] / 10000;
    }
  }
  for (i = 20; i >= 0; i--) {
    for (j = population[0][i] / 10000; j < width; j++) {
      putchar(' ');
    }
    for (j = 0; j < population[0][i] / 10000; j++) {
      putchar('*');
    }
    if (i == 20) {
      printf(" %5s ", "100+");
    } else {
      printf(" %2d-%2d ", i * 5, i * 5 + 4);
    }
    for (j = 0; j < population[1][i] / 10000; j++) {
      putchar('*');
    }
    putchar('\n');
  }
  return 0;
}
