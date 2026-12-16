#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
  FILE *input, *output;
  fpos_t *positions, pos;
  size_t count = 0, capacity = 16;
  int c, line_start = 1;

  if (argc != 3) {
    fprintf(stderr, "usage: %s input output\n", argv[0]);
    return 1;
  }
  if (strcmp(argv[1], argv[2]) == 0) {
    return 1;
  }

  input = fopen(argv[1], "r");
  if (input == NULL) {
    return 1;
  }

  positions = malloc(capacity * sizeof(fpos_t));
  if (positions == NULL) {
    fclose(input);
    return 1;
  }
  fgetpos(input, &pos);

  while ((c = fgetc(input)) != EOF) {
    if (line_start) {
      if (count == capacity) {
        fpos_t *new_positions =
            realloc(positions, capacity * 2 * sizeof(fpos_t));
        if (new_positions == NULL) {
          free(positions);
          fclose(input);
          return 1;
        }
        positions = new_positions;
        capacity *= 2;
      }
      positions[count++] = pos;
      line_start = 0;
    }
    if (c == '\n') {
      fgetpos(input, &pos);
      line_start = 1;
    }
  }

  output = fopen(argv[2], "w");
  if (output == NULL) {
    free(positions);
    fclose(input);
    return 1;
  }

  while (count > 0) {
    fsetpos(input, &positions[--count]);
    while ((c = fgetc(input)) != EOF) {
      fputc(c, output);
      if (c == '\n') {
        break;
      }
    }
  }

  free(positions);
  fclose(input);
  fclose(output);
  return 0;
}
