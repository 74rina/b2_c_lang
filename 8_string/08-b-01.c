#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>

#define DICT_FILE "/usr/share/dict/words"

char *load_dict_file(void);
void free_dict_buf(char *);

struct TrieNode {
  char c;
  int is_word;
  struct TrieNode *child;
  struct TrieNode *next;
};

int is_letter(int c) {
  return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

char lower_case(char c) {
  if (c >= 'A' && c <= 'Z') {
    return c + ('a' - 'A');
  }
  return c;
}

struct TrieNode *new_node(char c) {
  struct TrieNode *node = malloc(sizeof(struct TrieNode));
  if (node == NULL) {
    fprintf(stderr, "out of memory\n");
    exit(1);
  }
  node->c = c;
  node->is_word = 0;
  node->child = NULL;
  node->next = NULL;
  return node;
}

struct TrieNode *find_child(struct TrieNode *node, char c) {
  struct TrieNode *cur = node->child;
  while (cur != NULL) {
    if (cur->c == c) {
      return cur;
    }
    cur = cur->next;
  }
  return NULL;
}

void add_word(struct TrieNode *root, char *word, size_t n) {
  struct TrieNode *cur = root;
  for (size_t i = 0; i < n; i++) {
    char c = lower_case(word[i]);
    struct TrieNode *child = find_child(cur, c);
    if (child == NULL) {
      child = new_node(c);
      child->next = cur->child;
      cur->child = child;
    }
    cur = child;
  }
  cur->is_word = 1;
}

int search_word(struct TrieNode *root, char *word, size_t n) {
  struct TrieNode *cur = root;
  for (size_t i = 0; i < n; i++) {
    cur = find_child(cur, lower_case(word[i]));
    if (cur == NULL) {
      return 0;
    }
  }
  return cur->is_word;
}

void print_word(struct TrieNode *root, char *word, size_t n) {
  size_t len = n;
  while (len > 0 && word[len - 1] == '\'') {
    len--;
  }

  int found = search_word(root, word, len);
  if (!found) {
    printf("\x1b[4m\x1b[31m");
  }
  fwrite(word, sizeof(char), len, stdout);
  if (!found) {
    printf("\x1b[0m\x1b[39m");
  }
  fwrite(word + len, sizeof(char), n - len, stdout);
}

void free_trie(struct TrieNode *node) {
  if (node == NULL) {
    return;
  }
  struct TrieNode *cur = node->child;
  while (cur != NULL) {
    struct TrieNode *next = cur->next;
    free_trie(cur);
    cur = next;
  }
  free(node);
}

int main() {
  char *dict_buf;

  dict_buf = load_dict_file();

  /* write preprocessing here */
  // 辞書の各行を小文字にそろえてトライ木に登録する
  struct TrieNode *root = new_node('\0');
  char *p = dict_buf;
  while (*p != '\0') {
    char *word = p;
    while (*p != '\n' && *p != '\0') {
      p++;
    }
    size_t len = p - word;
    if (len > 0 && word[len - 1] == '\r') {
      len--;
    }
    if (len > 0) {
      add_word(root, word, len);
    }
    if (*p == '\n') {
      p++;
    }
  }

  free_dict_buf(dict_buf);

  /* write spell checking here */
  size_t capacity = 256;
  size_t len = 0;
  char *word = malloc(capacity);
  if (word == NULL) {
    free_trie(root);
    fprintf(stderr, "out of memory\n");
    return 1;
  }

  int c;
  while ((c = getchar()) != EOF) {
    if (is_letter(c) || (c == '\'' && len > 0)) {
      if (len == capacity) {
        char *new_word = realloc(word, capacity * 2);
        if (new_word == NULL) {
          free(word);
          free_trie(root);
          fprintf(stderr, "out of memory\n");
          return 1;
        }
        word = new_word;
        capacity *= 2;
      }
      word[len++] = c;
    } else {
      if (len > 0) {
        print_word(root, word, len);
        len = 0;
      }
      putchar(c);
    }
  }
  if (len > 0) {
    print_word(root, word, len);
  }
  free(word);
  free_trie(root);

  return 0;
}

char *load_dict_file(void) {
  FILE *fp;
  struct stat stat_buf;
  size_t file_size;
  char *buf;

  if ((fp = fopen(DICT_FILE, "r")) == NULL) {
    fprintf(stderr, "failed to open file: %s\n", DICT_FILE);
    exit(1);
  }
  if (fstat(fileno(fp), &stat_buf) == -1) {
    fprintf(stderr, "failed to get file status\n");
    exit(1);
  }
  file_size = stat_buf.st_size;
  buf = (char *)malloc(file_size + 1);
  if (buf == NULL) {
    fprintf(stderr, "out of memory\n");
    exit(1);
  }
  if (fread(buf, sizeof(char), file_size, fp) != file_size) {
    fprintf(stderr, "failed to read file\n");
  }
  fclose(fp);
  buf[file_size] = '\0';
  return buf;
}

void free_dict_buf(char *dict_buf) { free(dict_buf); }
