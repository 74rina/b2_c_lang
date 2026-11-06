#include <stdio.h>
#include <stdlib.h>

// 循環双方向リスト
struct ListNode {
  int data;
  int count;
  struct ListNode *next;
  struct ListNode *prev;
};

// p の指す要素の直前に w の指す要素を挿入する
// p.prev -> w -> p
// p の指す要素の直前に w を挿入する
void insert(struct ListNode *p, struct ListNode *w) {
  w->prev = p->prev;
  p->prev->next = w;
  p->prev = w;
  w->next = p;
}

// 先頭要素 p を受け取り、w の数字を挿入する位置を返す
// p->w->q->r だとしたらqを返す
struct ListNode *insert_pos(struct ListNode *head, int target_num) {
  struct ListNode *cur = head->next;
  while (cur != head) {
    if (cur->data >= target_num) {
      return cur;
    }
    cur = cur->next;
  }
  return head;
}

// 双方向リストを検索する
struct ListNode *search(struct ListNode *head, int target_data) {
  struct ListNode *cur = head->next;
  while (cur != head) {
    if (cur->data == target_data) {
      return cur;
    }
    cur = cur->next;
  }
  return NULL;
}

// 昇順で出力
void print_asc(struct ListNode *head) {
  struct ListNode *cur = head->next;
  while (cur != head) {
    printf("[%d]: %d\n", cur->data, cur->count);
    cur = cur->next;
  }
}

int main() {
  // 番兵ノード
  struct ListNode *dummy_head = malloc(sizeof(struct ListNode));
  if (dummy_head == NULL) {
    return 1;
  }
  dummy_head->next = dummy_head;
  dummy_head->prev = dummy_head;
  dummy_head->data = 0;
  dummy_head->count = 0;

  int d;
  for (; scanf("%d", &d) != EOF;) {
    // num.dataが双方向リストに存在したら、count++
    struct ListNode *found = search(dummy_head, d);
    if (found != NULL) {
      found->count++;
    }

    // しない場合は適切な位置に挿入
    else {
      struct ListNode *num = malloc(sizeof(struct ListNode));
      if (num == NULL) {
        return 1;
      }
      num->data = d;
      num->count = 1;

      struct ListNode *num_nxt = insert_pos(dummy_head, d);
      insert(num_nxt, num);
    }
  }

  print_asc(dummy_head);

  // メモリ解放
  struct ListNode *cur = dummy_head->next;
  while (cur != dummy_head) {
    struct ListNode *next = cur->next;
    free(cur);
    cur = next;
  }

  free(dummy_head);
  return 0;
}