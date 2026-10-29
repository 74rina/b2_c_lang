#include "stdbool.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

bool isPalindrome(char word[], int n) {
  if (n <= 0) {
    return true;
  }

  char *left = word;
  char *right = left + n - 1;

  while (left < right) {
    // 無視：スペース，カンマ，ピリオド，疑問符，びっくりマーク，アポストロフィ，クォテーション，コロン，セミコロンとする．
    if (*left == ' ' || *left == ',' || *left == '.' || *left == '?' ||
        *left == '!' || *left == '\'' || *left == '\"' || *left == ':' ||
        *left == ';') {
      left++;
      continue;
    }
    if (*right == ' ' || *right == ',' || *right == '.' || *right == '?' ||
        *right == '!' || *right == '\'' || *right == '\"' || *right == ':' ||
        *right == ';') {
      right--;
      continue;
    }

    // 大文字と小文字も区別しない．-> 小文字で比較する。
    if (tolower(*left) != tolower(*right)) {
      return false;
    }
    left++;
    right--;
  }
  return true;
}

void print_word(char word[], int n) {
  printf("input string: ");

  for (int i = 0; i < n; i++) {
    printf("%c", word[i]);
  }
  printf("\n");
}

void print_word_reverse(char word[], int n) {
  printf("reversed string: ");

  for (int i = 0; i < n; i++) {
    printf("%c", word[n - 1 - i]);
  }
  printf("\n");
}

int main(void) {
  printf("input string (maxlen = 32): ");

  int c, cur = 0;
  char word[32];
  while ((c = getchar()) != '\n' && c != EOF) {
    if (cur >= 32) {
      printf("input too long");
      exit(1);
    }
    word[cur] = c;
    cur++;
  }

  int word_len = cur;

  print_word(word, word_len);
  print_word_reverse(word, word_len);

  if (isPalindrome(word, word_len)) {
    printf("Yes! Palindrome!\n");
  } else {
    printf("No...\n");
  }
}