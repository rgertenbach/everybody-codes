#include "../../../clib/string/split.h"
#include "../../../clib/string/str.h"
#include "bitmask.h"
#include "trie.h"
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFSIZE 4096
#define RUNELEN 1000
#define MAXLINES 1000

void
strrev(char * const restrict dest, char const * const src)
{
    size_t len = strlen(src);
    for (size_t i = 0; i < len; ++i) {
        dest[i] = src[len - i - 1];
    }
    dest[len] = '\0';
}

size_t
popcount(uint64_t mask)
{
    size_t n = 0;
    while (mask) {
        n += mask & 1;
        mask >>= 1;
    }
    return n;
}

size_t
count_total_matching_substrs(
    char const * const s, struct TrieNode const * const trie
)
{
    size_t result = 0;
    if (trie->end) {
        result++;
    }
    if (*s == '\0') {
        return result;
    }
    if (trie->children[*s - 'A']) {
        result
            += count_total_matching_substrs(s + 1, trie->children[*s - 'A']);
    }
    if (trie->is_root) {
        result += count_total_matching_substrs(s + 1, trie);
    }
    return result;
}

size_t
count_total_runic_chars(
    char const * const s,
    struct TrieNode const * const trie,
    struct TrieNode const * const rtrie
)
{
    // printf("%s\n", s);
    char buf[sizeof(struct Bitmask) + 8 * sizeof(int64_t)];
    struct Bitmask * mask = (struct Bitmask *) buf;
    mask->cap = 8;
    memset(mask->mask, 0, 8 * sizeof(int64_t));
    // struct Bitmask mask
    highlight_substr(mask, s, trie);
    highlight_substr(mask, s, rtrie);

    // for (size_t i = 0; s[i] != '\0'; ++i) {
    //     if (mask & (1ULL << i)) {
    //         putchar('x');
    //     } else {
    //         putchar(' ');
    //     }
    // }

    size_t out = bitmask_pop(mask);
    // printf(" -> %zu\n\n", out);
    // printf("\n\n");
    return out;
}

void
parse_input(
    FILE * const input,
    char ** const lines,
    size_t * const n_lines,
    struct TrieNode * const trie,
    struct TrieNode * const rtrie
)
{
    // Read Runes.
    char buf[RUNELEN * RUNELEN];
    if (!fgets(buf, RUNELEN * RUNELEN, input)) {
        exit(1);
    }
    char runebuf[RUNELEN * RUNELEN];
    char * runes[RUNELEN];
    for (size_t i = 0; i < RUNELEN; ++i) {
        runes[i] = runebuf + i * RUNELEN;
    }
    str_remove_prefix(buf, "WORDS:");
    str_rstrip(buf, "\n");
    size_t n_runes = strnsplit(runes, buf, ",", RUNELEN, RUNELEN);

    for (size_t i = 0; i < n_runes; ++i) {
        char reversed[RUNELEN];
        strrev(reversed, runes[i]);
        trie_add(trie, runes[i]);
        trie_add(rtrie, reversed);
    }
    fgetc(input);  // Skip newline

    // Read Text.
    *n_lines = 0;
    while ((fgetc(input)) != EOF) {
        fseek(input, -1, SEEK_CUR);
        strcpy(lines[*n_lines], fgets(buf, MAXLINES, input));
        str_rstrip(lines[*n_lines], "\n");
        (*n_lines)++;
    }
}

void
part1(
    struct TrieNode const * const runes,
    char const * const * const lines,
    size_t const n_lines
)
{
    size_t result = 0;
    for (size_t i = 0; i < n_lines; ++i) {
        result += count_total_matching_substrs(lines[i], runes);
    }
    printf("Runes: %zu\n", result);
}

void
part2(
    char const * const * const lines,
    size_t const n_lines,
    struct TrieNode const * const runes,
    struct TrieNode const * const rrunes
)
{
    size_t result = 0;
    for (size_t i = 0; i < n_lines; ++i) {
        result += count_total_runic_chars(lines[i], runes, rrunes);
    }
    printf("Runes: %zu\n", result);
}

void
part3(
    char const * const * const rows,
    size_t const n_rows,
    struct TrieNode const * const runes,
    struct TrieNode const * const rrunes
)
{
    size_t const n_cols = strlen(rows[0]);

    // Tile.
    char tiled_buf[MAXLINES * MAXLINES];
    char * tiled[MAXLINES];
    for (size_t i = 0; i < MAXLINES; ++i) {
        tiled[i] = tiled_buf + i * MAXLINES;
    }
    char rot_buf[MAXLINES * MAXLINES];
    char * rotated[MAXLINES];
    for (size_t i = 0; i < MAXLINES; ++i) {
        rotated[i] = rot_buf + i * MAXLINES;
    }

    for (size_t ri = 0; ri < n_rows; ++ri) {
        for (size_t row = 0; row < n_rows; ++row) {
            for (size_t ci = 0; ci < 2; ++ci) {
                for (size_t col = 0; col < n_cols; ++col) {
                    tiled[ri * n_rows + row][ci * n_cols + col]
                        = rows[row][col];
                    rotated[ri * n_rows + row][ci * n_cols + col]
                        = tiled[ci * n_cols + col][ri * n_rows + row];
                }
            }
        }
    }

    // Rotate
    for (size_t row = 0; row < 2 * n_rows; ++row) {
        for (size_t col = 0; col < 2 * n_cols; ++col) {}
    }

    (void)rows;
    (void)n_rows;
    (void)runes;
    (void)rrunes;
    printf("Not implemented\n");
}

int
main(int argc, char ** argv)
{
    if (argc < 3) {
        fprintf(stderr, "Part and input filename must be supplied.\n");
        return 1;
    }
    FILE * file = fopen(argv[2], "r");
    if (!file) {
        printf("Failed to open file %s\n", argv[2]);
        exit(1);
    }

    char linebuf[MAXLINES * MAXLINES];
    char * lines[MAXLINES] = { 0 };
    size_t n_lines;
    for (size_t i = 0; i < MAXLINES; ++i) {
        lines[i] = linebuf + i * RUNELEN;
    }
    struct TrieNode * trie = new_trie();
    trie->is_root = true;
    struct TrieNode * rtrie = new_trie();
    rtrie->is_root = true;
    parse_input(file, lines, &n_lines, trie, rtrie);

    if (!strcmp(argv[1], "1")) {
        part1(trie, (char const * const * const)lines, n_lines);
    } else if (!strcmp(argv[1], "2")) {
        part2((char const * const * const)lines, n_lines, trie, rtrie);
    } else if (!strcmp(argv[1], "2")) {
        part3((char const * const * const)lines, n_lines, trie, rtrie);
    }
}
