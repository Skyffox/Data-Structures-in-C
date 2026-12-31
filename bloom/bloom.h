#ifndef BLOOM_H
#define BLOOM_H

/*
 * This header file contains the function that filters lines with a Bloom
 * filter.
 */

#include <stddef.h>

/*
 * Copy the lines from stdin to stdout, without the lines that occurred before.
 * k is the number of hash functions to use, ks is a set of k pointers to their
 * seeds, and n is the size of the Bloom filter in bits. A line can also be left
 * out by mistake, the chance of this is smaller with a larger n.
 * Return 0 if successful, 1 otherwise.
 */
int bloom_function(size_t k, void *ks[k], size_t n);

#endif
