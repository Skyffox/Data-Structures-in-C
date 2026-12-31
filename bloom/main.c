/*
 * This file reads the input from the user and uses the Bloom filter function
 * computed in bloom.c to delete any duplicates from the input.
 */

#include <stdio.h>
#include <stdlib.h>

#include "bloom.h"

/*
 * Free the `k` hashfunc arguments created by `init_ks`.
 */
static void free_ks(size_t k, void *ks[k])
{
    for (size_t i = 0; i < k; i++) {
        free(ks[i]);
    }
    free(ks);
}

/*
 * Initialize the hashfunc arguments using the given `k` command line arguments
 * `kv_args`. It returns these arguments converted in a fresh void pointer
 * array.
 */
static void **init_ks(size_t k, char *kv_args[k])
{
    void **ks;

    if (!(ks = calloc(k, sizeof(void *)))) {
        return NULL;
    }
    for (size_t i = 0; i < k; i++) {
        long *param = malloc(sizeof(long));
        if (!param) {
            free_ks(k, ks);
            return NULL;
        }
        *param = atol(kv_args[i]);
        ks[i] = param;
    }
    return ks;
}

/*
 * The main checks for the amount of arguments the user gives on input. It also
 * calls the bloom_function() function from bloom.c which applies the bloom
 * filter, at the end of the function all the used parameters will be freed.
 */
int main(int argc, char *argv[])
{
    long k = argc > 3 ? atol(argv[1]) : 0;
    long n = argc > 3 ? atol(argv[2]) : 0;

    if (k < 1 || n < 1 || k != argc - 3) {
        printf("usage: %s <k> <n> <ks>\n", argv[0]);
        return EXIT_FAILURE;
    }

    void **ks = init_ks(k, argv + 3);
    if (!ks) {
        perror("malloc");
        return EXIT_FAILURE;
    }

    int result = bloom_function(k, ks, n);
    free_ks(k, ks);

    return result == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
