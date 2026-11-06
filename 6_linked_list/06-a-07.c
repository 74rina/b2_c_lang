#include <stdio.h>
#include <stdlib.h>

// 学生データ
struct data_t {
  int id;
  int math;
  int science;
  int english;
  double average;

  // 学籍番号順の双方向リスト
  struct data_t *id_fp;
  struct data_t *id_bp;

  // 平均点順の双方向リスト
  struct data_t *avg_fp;
  struct data_t *avg_bp;
};

// 学籍番号の昇順で挿入
void insert_id(struct data_t *head, struct data_t *w) {
  struct data_t *cur = head->id_fp;

  // 挿入位置を探す
  while (cur != head && cur->id < w->id) {
    cur = cur->id_fp;
  }

  // cur の直前に w を挿入
  w->id_fp = cur;
  w->id_bp = cur->id_bp;
  cur->id_bp->id_fp = w;
  cur->id_bp = w;
}

// 平均点の昇順で挿入
void insert_avg(struct data_t *head, struct data_t *w) {
  struct data_t *cur = head->avg_fp;

  // 挿入位置を探す
  while (cur != head && cur->average <= w->average) {
    cur = cur->avg_fp;
  }

  // cur の直前に w を挿入
  w->avg_fp = cur;
  w->avg_bp = cur->avg_bp;
  cur->avg_bp->avg_fp = w;
  cur->avg_bp = w;
}

// 学籍番号順に表示
void print_id(struct data_t *head) {
  printf("[ID]\n");

  struct data_t *cur = head->id_fp;

  while (cur != head) {
    printf("ID : %d, Math : %d, Science : %d, English : %d\n", cur->id,
           cur->math, cur->science, cur->english);
    cur = cur->id_fp;
  }
}

// 平均点順に表示
void print_avg(struct data_t *head) {
  printf("[Average]\n");

  struct data_t *cur = head->avg_fp;

  while (cur != head) {
    printf("Average : %f, ID : %d\n", cur->average, cur->id);
    cur = cur->avg_fp;
  }
}

int main() {
  // 番兵ノード
  struct data_t id_head = {0};
  struct data_t avg_head = {0};

  // 循環双方向リストとして初期化
  id_head.id_fp = &id_head;
  id_head.id_bp = &id_head;

  avg_head.avg_fp = &avg_head;
  avg_head.avg_bp = &avg_head;

  while (1) {
    int id, math, science, english;

    printf("Input ID, Math, Science English : ");

    if (scanf("%d", &id) != 1) {
      break;
    }

    // 負の学籍番号で終了
    if (id < 0) {
      break;
    }

    if (scanf("%d %d %d", &math, &science, &english) != 3) {
      break;
    }

    // 学生データを確保
    struct data_t *w = malloc(sizeof(struct data_t));
    if (w == NULL) {
      return 1;
    }

    w->id = id;
    w->math = math;
    w->science = science;
    w->english = english;
    w->average = (math + (double)science + english) / 3.0;

    // 2つのリストに同じノードを挿入
    insert_id(&id_head, w);
    insert_avg(&avg_head, w);
  }

  // 表示
  print_id(&id_head);
  print_avg(&avg_head);

  // メモリ解放
  struct data_t *cur = id_head.id_fp;
  while (cur != &id_head) {
    struct data_t *nxt = cur->id_fp;
    free(cur);
    cur = nxt;
  }
}