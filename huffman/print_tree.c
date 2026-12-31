/*
 * This file prints all the leaves and internal nodes of a tree in the Reverse
 * Polish Notation. The Reverse Polish Notation is a mathematical notation in
 * which every operator follows all of its operands. Every leaf is represented
 * by a letter and every internal node by a dot. Meaning the letters are
 * followed by dots.
 */

#include "huffman.h"
#include <stdio.h>

/*
 * A leaf is printed as its letter. For an internal node both subtrees are
 * printed first, followed by the dot.
 */
void print_tree(tree_t root)
{
    if (root->left == NULL) {
        putchar(root->letter);
    }
    else {
        print_tree(root->left);
        print_tree(root->right);
        putchar(SPECIAL_CHAR);
    }
}
