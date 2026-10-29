#include "stdbool.h"
#include <stdio.h>
#include <stdlib.h>

bool isPalindrome(char word[], int n) {
  if (n <= 0) {
    return true;
  }

  char *left = word;
  char *right = left + n - 1;

  while (left < right) {
    if (*left != *right) {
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
    if (cur < 32) {
      word[cur] = c;
      cur++;
    }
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