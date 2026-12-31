#include <stdio.h>
#include <stdlib.h>

#include "huffman.h"

#define READ_SIZE 80

/*
 * Read all of stdin into a string, which must be freed by the caller. The
 * string grows while reading, so that there is always room for the next
 * READ_SIZE bytes and the terminating '\0'.
 */
char *read_data(void)
{
    size_t allocated = 0;
    size_t len = 0;
    char *result = calloc(1, 1);
    if (0 == result) {
        perror("calloc");
        exit(1);
    }
    while (!feof(stdin) && !ferror(stdin)) {
        while (len + READ_SIZE >= allocated) {
            allocated = 2 * allocated + 1;
            result = realloc(result, allocated);
            if (0 == result) {
                perror("realloc");
                exit(1);
            }
        }
        len += fread(result + len, 1, READ_SIZE, stdin);
    }
    // Drop the newline that ends the input, it is not part of the data.
    if (len > 0 && result[len - 1] == '\n') {
        len--;
    }
    result[len] = '\0';
    return result;
}
