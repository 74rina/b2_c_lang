#include <stdio.h>
#include <stdlib.h>

// 双方向リスト
struct number {
  int data;
  struct number *next;
  struct number *prev;
};

int main() {
  printf("input 5 numbers: ");

  struct number *head = NULL;
  struct number *cur = NULL;

  for (int i = 0; i < 5; i++) {
    struct number *num = malloc(sizeof(struct number));
    if (num == NULL)
      return 1;

    if (scanf("%d", &num->data) != 1) {
      free(num);
      return 1;
    }
    num->next = NULL;
    num->prev = cur;

    if (cur == NULL) {
      head = num;
    } else {
      cur->next = num;
    }
    cur = num;
  }
  struct number *tail = cur;

  // 昇順
  cur = head;
  printf("number list: ");
  while (cur != NULL) {
    printf("%d ", cur->data);
    cur = cur->next;
  }
  printf("\n");

  // 逆順
  cur = tail;
  printf("number list: ");
  while (cur != NULL) {
    printf("%d ", cur->data);
    cur = cur->prev;
  }
  printf("\n");

  // メモリ解放
  cur = head;
  while (cur != NULL) {
    struct number *next = cur->next;
    free(cur);
    cur = next;
  }
}