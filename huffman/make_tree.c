#include "huffman.h"
#include <stdio.h>
#include <stdlib.h>

/* Make a node, or a leaf if left and right are NULL. Quits if out of memory. */
tree_t make_tree(char letter, tree_t left, tree_t right)
{
    tree_t node = malloc(sizeof(struct node));
    if (0 == node) {
        perror("malloc");
        exit(1);
    }
    node->letter = letter;
    node->left = left;
    node->right = right;
    return node;
}

/* Free a tree and all of its subtrees. */
void free_tree(tree_t tree)
{
    if (!tree) {
        return;
    }
    free_tree(tree->left);
    free_tree(tree->right);
    free(tree);
}
