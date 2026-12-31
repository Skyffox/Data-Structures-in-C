/*
 * This file gives the user the ability to create an arbitrary tree, which
 * in turn can be encoded and after that be decoded by the respective programs.
 */

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

#include "huffman.h"
#include "stack.h"

/*
 * This function quits the program because the input does not describe a tree.
 */
static void malformed_tree(void)
{
    fprintf(stderr, "malformed tree\n");
    exit(1);
}

/*
 * The input is a tree in the notation of print_tree(). For letters encountered
 * in the input a tree is pushed on the stack, with the input letter. When a dot
 * is encountered a pop is performed twice and then a new tree is made which is
 * then pushed onto the stack. The right subtree was pushed last, so it is
 * popped first.
 */
tree_t load_tree(char *input)
{
    struct stack *s = stack_init();
    if (s == NULL) {
        perror("malloc");
        exit(1);
    }

    for (char *p = input; *p != '\0'; p++) {
        tree_t node;

        if (isalpha((unsigned char)*p)) {
            node = make_tree(*p, NULL, NULL);
        }
        else if (*p == SPECIAL_CHAR) {
            tree_t right = stack_pop(s);
            tree_t left = stack_pop(s);
            if (left == NULL) {
                malformed_tree();
            }
            node = make_tree(0, left, right);
        }
        else {
            continue;
        }
        if (stack_push(s, node) != 0) {
            malformed_tree();
        }
    }

    tree_t complete_tree = stack_pop(s);
    if (!stack_empty(s)) {
        malformed_tree();
    }
    stack_cleanup(s);

    return complete_tree;
}
