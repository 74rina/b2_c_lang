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

// 先頭要素 p を受け取り、w の挿入する位置を返す
// p->w->q->r だとしたらqを返す
struct data_t *insert_pos(struct data_t *p, struct data_t *w) {
  struct data_t *cur = p;
  while (cur != NULL) {
    if (cur->data >= w->data) {
      return cur;
    }
    cur = cur->next;
  }
  return NULL;
}

// 昇順で表示
void printasc(struct data_t *p) {
  while (p != NULL) {
    printf("%d ", p->data);
    p = p->next;
  }
  printf("\n");
}

// 降順で表示
void printdsc(struct data_t *p) {
  while (p != NULL && p->next != NULL) {
    p = p->next;
  }
  while (p != NULL) {
    printf("%d ", p->data);
    p = p->prev;
  }
  printf("\n");
}

int main() {
  struct data_t *head = NULL;

  int d;
  for (; scanf("%d", &d) != EOF;) {
    struct data_t *num = malloc(sizeof(struct data_t));
    if (num == NULL) {
      return 1;
    }
    num->data = d;
    num->next = NULL;
    num->prev = NULL;

    if (head == NULL) {
      head = num;
    } else {
      struct data_t *num_nxt = insert_pos(head, num);
      if (num_nxt != NULL) {
        insert(num_nxt, num);

        // 先頭に挿入した場合
        if (num_nxt == head) {
          head = num;
        }
      } else {
        struct data_t *cur = head;

        while (cur->next != NULL) {
          cur = cur->next;
        }

        cur->next = num;
        num->prev = cur;
      }
    }
  }

  // EOFが来たら
  printasc(head);
  printdsc(head);

  // メモリ解放
  struct data_t *cur = NULL;
  cur = head;
  while (cur != NULL) {
    struct data_t *nxt = cur->next;
    free(cur);
    cur = nxt;
  }
}
