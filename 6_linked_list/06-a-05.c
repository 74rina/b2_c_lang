#include <stdio.h>
#include <stdlib.h>

// 双方向リスト（循環する）
struct data {
  int num;
  struct data *fp; // next
  struct data *bp; // prev
};

// 末尾に追加
void push(struct data *dummy_head, int n) {
  printf("push %d\n", n);
  struct data *new_node = malloc(sizeof(struct data));
  if (new_node == NULL) {
    return;
  }
  new_node->num = n;

  // ... -> x -> tail -> <new> -> dummy_head -> x -> ...
  struct data *tail = dummy_head->bp;
  new_node->fp = dummy_head;
  new_node->bp = tail;
  tail->fp = new_node;
  dummy_head->bp = new_node;
}

// 先頭を削除
int pop_queue(struct data *dummy_head) {
  if (dummy_head->fp == dummy_head) {
    return -1;
  }
  struct data *head = dummy_head->fp;
  int n = head->num;

  dummy_head->fp = head->fp;
  head->fp->bp = dummy_head;

  free(head);
  printf("pop %d (queue)\n", n);
  return n;
}

// 末尾を削除
int pop_stack(struct data *dummy_head) {
  if (dummy_head->bp == dummy_head) {
    return -1;
  }
  struct data *tail = dummy_head->bp;
  int n = tail->num;

  dummy_head->bp = tail->bp;
  tail->bp->fp = dummy_head;

  free(tail);
  printf("pop %d (stack)\n", n);
  return n;
}

// リストを全て表示
void print_data(struct data *dummy_head) {
  struct data *cur = dummy_head->fp;

  printf("stored nums: ");
  while (cur != dummy_head) {
    printf("%d ", cur->num);
    cur = cur->fp;
  }
  printf("\n");
}

int main() {
  int i;
  struct data sentinel;
  sentinel.fp = sentinel.bp = &sentinel;
  push(&sentinel, 1);
  print_data(&sentinel);
  push(&sentinel, 2);
  print_data(&sentinel);
  push(&sentinel, 3);
  print_data(&sentinel);
  pop_queue(&sentinel);
  print_data(&sentinel);
  pop_stack(&sentinel);
  print_data(&sentinel);
  return 0;
}
