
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
  while (p->next != NULL) {
    p = p->next;
  }
  while (p != NULL) {
    printf("%d ", p->data);
    p = p->prev;
  }
  printf("\n");
}

// 先頭要素(番兵ノード)を受けとり、index 番目の要素を消去する
void remov(struct data_t *p, int index) {
  struct data_t *cur = p->next;

  // index 番目まで移動
  for (int i = 0; i < index && cur != p; i++) {
    cur = cur->next;
  }

  if (index < 0 || cur == p) {
    printf("List doesn't have the index number : %d\n", index);
    return;
  }

  cur->prev->next = cur->next;
  cur->next->prev = cur->prev;

  free(cur);
}

int main() {
  // 番兵ノード
  struct data_t dummy_head;
  dummy_head.next = &dummy_head;
  dummy_head.prev = &dummy_head;

  int d;
  printf("State Input\n");
  for (; scanf("%d", &d) == 1;) {
    struct data_t *new_node = malloc(sizeof(struct data_t));
    if (new_node == NULL) {
      return 1;
    }
    new_node->data = d;
    insert(&dummy_head, new_node);
  }

  clearerr(stdin);
  printf("State Remove\n");

  for (; scanf("%d", &d) == 1;) {
    remov(&dummy_head, d);
  }

  // リストの表示
  struct data_t *cur = dummy_head.next;
  while (cur != &dummy_head) {
    printf("[p: %p, bp: %p, fp: %p, data:%d]\n", (void *)cur, (void *)cur->prev,
           (void *)cur->next, cur->data);
    cur = cur->next;
  }

  // メモリ解放
  while (dummy_head.next != &dummy_head) {
    remov(&dummy_head, 0);
  }
}
