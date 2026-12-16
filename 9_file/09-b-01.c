#include <stdio.h>

#define MAX_SYMBOLS 26
#define MAX_NODES (MAX_SYMBOLS * 2 - 1)

struct node_t {
  char symbol;
  double probability;
  int left;
  int right;
  int used;
};

int find_minimum(struct node_t nodes[], int count) {
  int minimum = -1;

  for (int i = 0; i < count; i++) {
    if (!nodes[i].used &&
        (minimum == -1 || nodes[i].probability < nodes[minimum].probability)) {
      minimum = i;
    }
  }
  return minimum;
}

void print_codes(struct node_t nodes[], int index, char code[], int length) {
  if (nodes[index].left == -1) {
    if (length == 0) {
      code[length++] = '0';
    }
    code[length] = '\0';
    printf("%c:%s\n", nodes[index].symbol, code);
    return;
  }

  code[length] = '0';
  print_codes(nodes, nodes[index].left, code, length + 1);
  code[length] = '1';
  print_codes(nodes, nodes[index].right, code, length + 1);
}

int main() {
  FILE *fp = fopen("09-b-01.txt", "r");
  struct node_t nodes[MAX_NODES];
  int count = 0;
  char symbol;
  double probability;

  if (fp == NULL) {
    return 1;
  }

  while (count < MAX_SYMBOLS &&
         fscanf(fp, " %c %lf", &symbol, &probability) == 2) {
    if (symbol < 'A' || symbol > 'Z' || probability < 0) {
      fclose(fp);
      return 1;
    }

    nodes[count].symbol = symbol;
    nodes[count].probability = probability;
    nodes[count].left = -1;
    nodes[count].right = -1;
    nodes[count].used = 0;
    count++;
  }

  fclose(fp);
  if (count == 0) {
    return 1;
  }

  int symbol_count = count;
  for (int i = 1; i < symbol_count; i++) {
    int left = find_minimum(nodes, count);
    nodes[left].used = 1;
    int right = find_minimum(nodes, count);
    nodes[right].used = 1;

    nodes[count].symbol = '\0';
    nodes[count].probability =
        nodes[left].probability + nodes[right].probability;
    nodes[count].left = left;
    nodes[count].right = right;
    nodes[count].used = 0;
    count++;
  }

  char code[MAX_SYMBOLS + 1];
  print_codes(nodes, count - 1, code, 0);
  return 0;
}
