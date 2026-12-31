/*
 * This file decodes the output of encode. The first line of the input is the
 * tree and the second line is the code, which is converted back to text with
 * the help of that tree. Any lines after that, such as the statistics, are
 * ignored.
 */

#include <stdio.h>
#include <stdlib.h>

#include "huffman.h"

/*
 * Read a single line of any length from stdin, without the newline.
 */
static char *my_get_line(void)
{
    size_t len = 0;
    size_t size = 128;
    char *line = malloc(size);
    int c = EOF;

    while (line != NULL && (c = getchar()) != EOF && c != '\n') {
        line[len++] = c;
        if (len == size) {
            size *= 2;
            char *bigger = realloc(line, size);
            if (bigger == NULL) {
                free(line);
            }
            line = bigger;
        }
    }
    if (line == NULL) {
        perror("malloc");
        exit(1);
    }
    if (c == EOF && len == 0) {
        fprintf(stderr, "expected a line with a tree and a line with a code\n");
        exit(1);
    }
    line[len] = '\0';
    return line;
}

/*
 * Follow the code through the tree: a '0' goes to the left and a '1' goes to
 * the right. When a leaf is reached its letter is printed, and the next code
 * starts at the top of the tree again. Other characters, such as the dot that
 * ends the code, are skipped.
 */
static void decode_input(tree_t tree, const char *string_code)
{
    tree_t current = tree;

    for (const char *p = string_code; *p != '\0'; p++) {
        if (*p != '0' && *p != '1') {
            continue;
        }
        if (tree->left != NULL) {
            current = *p == '0' ? current->left : current->right;
        }
        else if (*p == '1') {
            fprintf(stderr, "code does not match the tree\n");
            exit(1);
        }
        if (current->left == NULL) {
            putchar(current->letter);
            current = tree;
        }
    }
}

/*
 * Read the tree and the code, and print the decoded text. If the line with the
 * tree is empty then the example tree of fixed_tree() is used.
 */
int main(void)
{
    char *tree_line = my_get_line();
    char *string_code = my_get_line();

    tree_t tree = load_tree(tree_line);

    if (tree == 0) {
        tree = fixed_tree();
    }

    decode_input(tree, string_code);
    putchar('\n');

    // Cleanup.
    free(tree_line);
    free(string_code);
    free_tree(tree);

    return 0;
}
