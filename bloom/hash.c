/*
 * This file defines a family of k hash functions. A hash function is any
 * function that can be used to map data of arbitrary size to data of fixed
 * size. Hash functions are an essential ingredient of the bloom filter, to
 * test whether an element is a member of a set.
 */

#include <stdlib.h>

#include "hash.h"

/*
 * All hash functions use the same calculation, the seed is what makes them
 * different from each other.
 */
struct hashfunc {
    unsigned long seed;
};

/*
 * This function calculates the hash of a word. For every character the hash is
 * multiplied by (seed + 1) and the character is added, so that the order of the
 * characters matters. The hash is allowed to overflow: unsigned numbers wrap
 * around, so the same word always gives the same hash.
 */
static unsigned long hash_function(const char *str, unsigned long seed,
                                   size_t len)
{
    unsigned long result = 0;
    for (size_t i = 0; i < len; i++) {
        result = result * (seed + 1) + str[i];
    }
    return result;
}

/*
 * This function creates a fresh hashfunc array of size `k`. It is passed
 * an array, `ks` of `k` void pointers which serve as its arguments to
 * initialize the hash function with. Each of them must point to a (unsigned)
 * long, the seed. It returns `NULL` on failure.
 */
struct hashfunc *hash_alloc(size_t k, void *ks[k])
{
    struct hashfunc *f = calloc(k, sizeof(struct hashfunc));
    if (f) {
        for (size_t i = 0; i < k; i++) {
            f[i].seed = *(unsigned long *)ks[i];
        }
        return f;
    }
    return NULL;
}

/*
 * This function computes a hash for the given input `value` of length
 * `len` and the given index `f_index` in the given hashfunc array `f`. It
 * returns a single number, the hash of `value`.
 */
size_t hash(struct hashfunc *f, const size_t f_index, const size_t len,
            const char value[len])
{
    return hash_function(value, f[f_index].seed, len);
}

/*
 * Free a given hashfunc array `f` allocated by the `hash_alloc` function.
 */
void hash_free(struct hashfunc *f)
{
    free(f);
}
