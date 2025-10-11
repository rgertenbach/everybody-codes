#ifndef TRIE_H_
#define TRIE_H_

#include <stdbool.h>
#include <stddef.h>
#include "bitmask.h"

#define TRIE_CAP 27

struct TrieNode {
    struct TrieNode * children[TRIE_CAP];
    bool end;
    bool is_root;
};

void print_trie(struct TrieNode const * const trie, int const indent);
void trie_add(struct TrieNode * const root, char const * const s);
struct TrieNode * new_trie(void);

int prefix_match(char const * const s, struct TrieNode const * const trie);

void
highlight_substr(
    struct Bitmask * const mask,
    char const * const s,
    struct TrieNode const * const trie
);

#endif  // TRIE_H_
