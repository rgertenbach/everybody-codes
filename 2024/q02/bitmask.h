#ifndef BITMASK_H_
#define BITMASK_H_

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

struct Bitmask {
    size_t cap;
    uint64_t mask[];
};

void bitmask_init(struct Btimask * const mask);
void bitmask_set(struct Bitmask * mask, size_t const pos);
bool bitmask_get(struct Bitmask * mask, size_t const pos);
void bitmask_del(struct Bitmask * mask, size_t const pos);
size_t bitmask_pop(struct Bitmask * mask);

#endif  // BITMASK_H_
