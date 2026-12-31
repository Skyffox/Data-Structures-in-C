#ifndef HUFFMAN_H
#define HUFFMAN_H

// Read all the lines from stdin into a single in-memory string.
char *read_data(void);

// A node in the tree.
struct node;

// The tree type = pointer to a node.
typedef struct node *tree_t;

// The struct definition. A node is either a leaf with a letter, or an internal
// node which has both a left and a right subtree.
struct node {
    char letter; // Only used in a leaf.

    tree_t left, right; // Both are NULL in a leaf.
};

// Make a new tree node from the specified values.
tree_t make_tree(char letter, tree_t left, tree_t right);

// Produces an example tree.
tree_t fixed_tree(void);

// Special character used to load/print trees.
#define SPECIAL_CHAR '.'

// Convert the representation of a tree into a tree. Returns NULL if the input
// contains no tree, and exits with an error if the representation is malformed.
tree_t load_tree(char *);

// Output the representation of a tree.
void print_tree(tree_t);

// Count the number of nodes in the tree.
int count_tree(tree_t);

// Free Huffman tree.
void free_tree(tree_t tree);

// The code of a single letter, as a string of the characters '0' and '1'. The
// code_length is 0 if the letter is not in the tree.
typedef struct {
    int code_length;
    char bit_string[256];
} code;

// The encoding table type, the index is the letter.
typedef code encoding_table_t[256];

// Convert a tree to an encoding table.
encoding_table_t *compute_code_table(tree_t);

// Free code table.
void free_code_table(encoding_table_t *table);

// Output the bit string of a single code, returns the number of bits printed.
int print_code(code);

// Translate the input data using the encoding table and print the result. Adds
// the number of characters to num_encoded, and the number of bits to
// num_printed.
void encode_data(encoding_table_t *table, char *input_data, int *num_encoded,
                 int *num_printed);

#endif
