/*
 * This file prints a single code from the table made by compute_code_table().
 */

#include "huffman.h"
#include <stdio.h>

/*
 * This function prints the code of a single letter and returns the number of
 * bits that were printed. Nothing is printed for a letter that is not in the
 * tree, since its bit_string is empty.
 */
int print_code(code c)
{
    printf("%s", c.bit_string);

    return c.code_length;
}
