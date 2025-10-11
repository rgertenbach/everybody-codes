#include "bitmask.h"

void
bitmask_set(struct Bitmask * mask, size_t const pos)
{
    mask->mask[pos / 64] |= (1LL << pos % 64);
}

bool
bitmask_get(struct Bitmask * mask, size_t const pos)
{
    return mask->mask[pos / 64] & (1LL << pos % 64);
}

void
bitmask_del(struct Bitmask * mask, size_t const pos)
{
    mask->mask[pos / 64] &= ~(1LL << pos % 64);
}

size_t
bitmask_pop(struct Bitmask * mask)
{
    size_t p = 0;
    for (size_t i = 0; i < mask->bits / 64; ++i) {
        for (size_t off = 0; off < 64; ++off) {
            p += mask->mask[i] & (1LL << off);
        }
    }
    return p;
}
