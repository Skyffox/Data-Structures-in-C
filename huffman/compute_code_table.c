/*
 * This file translates a tree to a code table. It recursively goes through
 * the entire tree in order to produce a bitstring which gives the code that
 * represents the tree.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "huffman.h"

// The size of code.bit_string, including the terminating '\0'.
#define MAX_CODE_SIZE 256

/*
 * This function stores the code of every leaf under `root` in the result. The
 * code is the path from the top of the tree to the leaf: a '0' for every step
 * to the left and a '1' for every step to the right. The bit_string holds the
 * path to the current node and the depth is its length. The right subtree
 * simply overwrites what the left subtree has added to the path.
 */
static void traverse_tree(encoding_table_t *result, char *bit_string, int depth,
                          tree_t root)
{
    if (root->left == NULL) {
        code *c = &(*result)[(unsigned char)root->letter];
        bit_string[depth] = '\0';
        c->code_length = depth;
        strcpy(c->bit_string, bit_string);
        return;
    }
    if (depth == MAX_CODE_SIZE - 1) {
        fprintf(stderr, "tree is too deep\n");
        exit(1);
    }
    bit_string[depth] = '0';
    traverse_tree(result, bit_string, depth + 1, root->left);
    bit_string[depth] = '1';
    traverse_tree(result, bit_string, depth + 1, root->right);
}

/*
 * This function creates the code table and calls the traverse_tree function
 * and then returns the result.
 */
encoding_table_t *compute_code_table(tree_t root)
{
    encoding_table_t *result = calloc(1, sizeof(encoding_table_t));
    char bit_string[MAX_CODE_SIZE];

    if (result == 0) {
        perror("calloc");
        exit(1);
    }

    int depth = 0;
    if (root->left == NULL) {
        // The tree is a single leaf, so the path to it is empty. Use the code
        // "0" instead, otherwise the letters would be lost.
        bit_string[depth++] = '0';
    }
    traverse_tree(result, bit_string, depth, root);

    return result;
}

/*
 * This function deallocates the used memory of the encoding table.
 */
void free_code_table(encoding_table_t *table)
{
    free(table);
}
