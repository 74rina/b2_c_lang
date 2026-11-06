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
  // 先頭要素の直前にある番兵ノードで走査を止める
  struct data_t *sentinel = p->prev;
  struct data_t *cur = p;

  while (cur != sentinel) {
    printf("[p: %p, bp: %p, fp: %p, data: %d]\n", (void *)cur,
           (void *)cur->prev, (void *)cur->next, cur->data);
    cur = cur->next;
  }
}

int main() {
  struct data_t sentinel;
  sentinel.next = sentinel.prev = &sentinel;

  int d;
  for (; scanf("%d", &d) != EOF;) {
    struct data_t *num = malloc(sizeof(struct data_t));
    if (num == NULL) {
      return 1;
    }
    num->data = d;
    insert(&sentinel, num);
  }

  // EOFが来たら
  printall(sentinel.next);

  // メモリ解放
  struct data_t *cur = sentinel.next;
  while (cur != &sentinel) {
    struct data_t *nxt = cur->next; // cur->nextを退避させる
    free(cur);
    cur = nxt;
  }
}
