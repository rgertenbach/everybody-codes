#include "trie.h"
#include "bitmask.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern void
bitmask_init(struct Btimask * const mask)
{
}

size_t
trie_idx(char const c)
{
    size_t idx = -1;
    if (c == ' ') {
        idx = 26;
    } else {
        idx = c - 'A';
    }
    if (idx > TRIE_CAP) {
        abort();
    }
    return idx;
}

static struct TrieNode *
trie_get_child(struct TrieNode const * const trie, char const child)
{
    return trie->children[trie_idx(child)];
}

extern void
print_trie(struct TrieNode const * const trie, int const indent)
{
    if (trie->end) {
        printf("%*c\n", indent, '*');
    }
    for (unsigned char i = 0; i < TRIE_CAP; ++i) {
        if (trie->children[i]) {
            printf("%*c\n", indent, ((i < 26) ? 'A' : ' ') + i);
            print_trie(trie->children[i], indent + 2);
        }
    }
}

/**
 * @param foo bla
 */
extern void
trie_add(struct TrieNode * const root, char const * const s)
{
    if (*s == '\0') {
        root->end = true;
        return;
    }
    if (trie_get_child(root, *s) == NULL) {
        root->children[trie_idx(*s)] = new_trie();
    }
    trie_add(trie_get_child(root, *s), s + 1);
}

extern struct TrieNode *
new_trie(void)
{
    return calloc(1, sizeof(struct TrieNode));
}

extern int
prefix_match(char const * const s, struct TrieNode const * const trie)
{
    int best = -1;
    if (trie->end) {
        best = 0;
    }
    if (*s == '\0') {
        return best;
    }
    if (trie_get_child(trie, *s) != NULL) {
        int child = prefix_match(s + 1, trie_get_child(trie, *s));
        if (child++ > -1 && child > best) {
            best = child;
        }
    }
    return best;
}

void
highlight_substr(
    struct Bitmask * const mask,
    char const * const s,
    struct TrieNode const * const trie
)
{
    for (size_t start = 0; s[start] != '\0'; ++start) {
        int match = prefix_match(s + start, trie);
        if (match > 0) {
            for (size_t offset = 0; offset < (size_t)match; ++offset) {
                bitmask_set(mask, start + offset);
            }
        }
    }
}
