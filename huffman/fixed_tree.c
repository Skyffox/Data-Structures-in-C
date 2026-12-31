#include "huffman.h"

/*
 * Make the tree "ab.c.", which gives the codes a = 00, b = 01 and c = 1:
 *
 *       .
 *      / \
 *     i   c
 *    / \
 *   a   b
 */
tree_t fixed_tree(void)
{
    tree_t a = make_tree('a', 0, 0);
    tree_t b = make_tree('b', 0, 0);
    tree_t i = make_tree(0, a, b);
    tree_t c = make_tree('c', 0, 0);
    return make_tree(0, i, c);
}
