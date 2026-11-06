#include <stdio.h>
#include <stdlib.h>

// 双方向リスト
struct data_t {
  int data;
  struct data_t *next;
  struct data_t *prev;
};

// p の指す要素の直前に w の指す要素を挿入する
// p.prev -> w -> p
void insert(struct data_t *p, struct data_t *w) {
  w->prev = p->prev;
  if (p->prev != NULL)
    p->prev->next = w;
  p->prev = w;
  w->next = p;
}

// head を受け取る
void printall(struct data_t *p) {
  struct data_t *cur = NULL;
  cur = p;

  while (cur != NULL) {
    printf("[p: %p, bp: %p, fp: %p, data: %d]\n", &cur, &cur->prev, &cur->next,
           cur->data);
    cur = cur->next;
  }
}

int main() {
  struct data_t *head = NULL;
  struct data_t *cur = NULL;
  cur = head;

  int d;
  for (; scanf("%d", &d) != EOF;) {
    struct data_t *num = malloc(sizeof(struct data_t));
    if (num == NULL) {
      return 1;
    }
    num->data = d;
    num->prev = NULL;
    num->next = NULL;

    if (head == NULL) {
      // 最初の要素を受け付ける
      head = num;
    } else {
      insert(num, cur);
    }
    cur = num;
  }

  // EOFが来たら
  printall(head);

  // メモリ解放
  cur = head;
  while (cur != NULL) {
    struct data_t *nxt = cur->next; // cur->nextを退避させる
    free(cur);
    cur = nxt;
  }
}