/*
GCのReference Counting方式は、オブジェクトが何箇所から参照されているかを数え、
参照数が0になった瞬間にメモリを解放する手法である。

オブジェクトの参照とは、
int a = 2; などの宣言で+1、
int *b = &a; などの参照渡しで+1、とする。
b = a; などの値渡しは含めない。

GCの疑似コードを以下に示す。
*/

#include <stdio.h>
#include <stdlib.h>

#define GC_LIMIT 500

// 今使用中のメモリ領域サイズ
size_t allocated_bytes = 0;

// オブジェクトの定義（Reference Counting 方式用。自己参照）
typedef struct Object_GC {
  int *data;
  int ref_count; // 何箇所から参照されているか
  size_t size;
  struct Object_GC *next; // 別のオブジェクトへの参照
} Object_GC;

// Garbage Collection
void release(Object_GC *obj, size_t *allocated_bytes) {
  if (obj == NULL)
    return;

  obj->ref_count--;

  if (obj->ref_count == 0) {
    *allocated_bytes -= obj->size;
    free(obj->data);
    free(obj);

    Object_GC *next = obj->next;
    release(next, allocated_bytes);
  }
}

// Memory Allocation
Object_GC *allocate(size_t size, size_t *allocated_bytes) {
  Object_GC *obj = malloc(sizeof(Object_GC));
  if (obj == NULL)
    return NULL;

  obj->data = malloc(size);
  if (obj->data == NULL) {
    free(obj);
    return NULL;
  }

  obj->size = size;
  obj->ref_count = 1; // Reference Counting 方式で使用。
  obj->next = NULL;

  *allocated_bytes += size;

  return obj;
}

/*
この Reference Counting 方式の問題点として、循環参照が挙げられる。
循環参照が発生するケースを疑似コードで示す。
*/
void test_circular_reference() {
  size_t allocated_bytes = 0;

  Object_GC *a = allocate(sizeof(int), &allocated_bytes);
  Object_GC *b = allocate(sizeof(int), &allocated_bytes);

  // 循環参照を作る
  a->next = b;
  b->ref_count++;
  b->next = a;
  a->ref_count++;

  printf("Allocated: %zu bytes\n", allocated_bytes);
  printf("A: %d, B: %d\n", a->ref_count, b->ref_count);

  // a,bへの外部からの参照を消す
  release(a, &allocated_bytes);
  a = NULL;
  release(b, &allocated_bytes);
  b = NULL;

  printf("After freed: %zu bytes\n", allocated_bytes);
  printf("After freed: Allocated memory should actually be 0 bytes.\n");
}

int main() {
  test_circular_reference();
  return 0;
}