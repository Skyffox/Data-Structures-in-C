/*
 * This file encodes the text on stdin. It prints the tree that is being used,
 * the encoded text and some statistics. The output can be used directly as the
 * input of decode.
 */

#include <stdio.h>
#include <stdlib.h>

#include "huffman.h"

/*
 * The tree can be given as an argument, in the notation of print_tree(). The
 * tree is converted to a table with the code of every letter, which is then
 * used to encode the text.
 */
int main(int argc, char *argv[])
{
    char *input_data = read_data();

    // Select which tree to use.
    tree_t tree = 0;
    if (argc > 1) {
        tree = load_tree(argv[1]);
    }

    // Without a tree on the command line, fixed_tree() returns a premade tree.
    if (tree == 0) {
        tree = fixed_tree();
    }

    // Show the tree being used.
    print_tree(tree);
    putchar('\n');

    // Convert the tree to a code table.
    encoding_table_t *table = compute_code_table(tree);

    int num_printed = 0;
    int num_encoded = 0;

    // Encode and print the encoded data.
    encode_data(table, input_data, &num_encoded, &num_printed);

    // Print the statistics: the number of characters read, tree nodes and bits
    // printed, and the size of the code compared to 8 bits per character.
    int percentage = 0;
    if (num_encoded > 0) {
        percentage = (int)(100. * num_printed / (num_encoded * 8.));
    }
    printf(".\n%d %d %d %d%%\n", num_encoded, count_tree(tree), num_printed,
           percentage);

    // Cleanup.
    free(input_data);
    free_code_table(table);
    free_tree(tree);

    return 0;
}
