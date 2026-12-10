/*
   The usage of printf in this code is dangerous. Why?
   Explain here.

printf(buf) は、入力された文字列を表示形式を指定する書式文字列として扱う。
入力に %d や %s などが含まれると、渡していない引数を読み出してしまい、
メモリ内容が不正に読まれてしまう可能性がある。（フォーマットストリング攻撃）
*/

#include <stdio.h>
#include <stdlib.h>

#define MAX_BUF 256

int main() {
  char buf[MAX_BUF];
  fgets(buf, MAX_BUF, stdin);
  printf(buf);

  return 0;
}