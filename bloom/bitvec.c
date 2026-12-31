/*
 * This file produces a bit vector or bit array. A bit array is an array data
 * structure that compactly stores bits. Meaning in this bit array we are able
 * to manipulate single bits, this can be done using bitwise operations.
 */

#include <stdlib.h>

#include "bitvec.h"

#define BITS_PER_BYTE (8)

/*
 * A bitvector has a size in bits, and an array of bytes which each store eight
 * of those bits.
 */
struct vec {
    bit *data;
    size_t size;
};

/*
 * Creates a new vector which can hold `n` bits. It returns `NULL` if any
 * errors were encountered. The initial values of the array are set to zero.
 */
struct vec *bitvec_alloc(size_t n)
{
    if (n == 0) {
        return NULL;
    }

    struct vec *v = malloc(sizeof(struct vec));
    if (!v) {
        return NULL;
    }
    // Round up, so there is room for the last bits if n is not a multiple of 8.
    v->data = calloc((n - 1) / BITS_PER_BYTE + 1, sizeof(bit));
    if (!v->data) {
        free(v);
        return NULL;
    }
    v->size = n;
    return v;
}

/*
 * Release all memory allocated for a bitvector as allocated by `bitvec_alloc`.
 */
void bitvec_free(struct vec *vec)
{
    if (vec) {
        free(vec->data);
        free(vec);
    }
}

/*
 * Get the bit from `vec` at the given index `i`. The value is saved in `val`.
 * If any errors are encountered a suitable `ARRAY_*` error should be returned
 * and `val` should not be altered. Otherwise `ARRAY_OK` should be returned.
 * For the bonus of bitvec_get(), you divide the given index 'i' by 8 to find
 * the byte that holds the bit. We shift the wanted bit to the first position of
 * that byte, finally we do the AND operation since we are only interested in
 * the first value.
 */
int bitvec_get(struct vec *vec, size_t i, bit *val)
{
    if (i >= vec->size) {
        return ARRAY_OUT_OF_BOUNDS;
    }
    *val = (vec->data[i / BITS_PER_BYTE] >> (i % BITS_PER_BYTE)) & 1;
    return ARRAY_OK;
}

/*
 * Set the bit from `vec` at the given index `i` to `v`. `v` should be between
 * 0 and 1, however this is not guaranteed by the compiler.
 * If any errors are encountered a suitable `ARRAY_*` error should be returned
 * and `val` should not be altered. Otherwise `ARRAY_OK` should be returned.
 * For the bonus of bitvec_set(), find the byte in the same way as bitvec_get().
 * The mask is a 1 that gets shifted to the correct position.
 * If you set to 1 you use the OR operation, since one 1 is enough to give 1 as
 * a result. If you set to 0 you perform the AND operation with the inverse of
 * the mask, which will always result in 0 at that position and leaves the other
 * bits as they were.
 */
int bitvec_set(struct vec *vec, size_t i, bit v)
{
    if (i >= vec->size) {
        return ARRAY_OUT_OF_BOUNDS;
    }
    if (v > 1) {
        return ARRAY_ILLEGAL_VARIABLE;
    }

    bit mask = 1 << (i % BITS_PER_BYTE);
    if (v == 1) {
        vec->data[i / BITS_PER_BYTE] |= mask;
    }
    else {
        vec->data[i / BITS_PER_BYTE] &= ~mask;
    }
    return ARRAY_OK;
}
