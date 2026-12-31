/*
 * In this file we are going to implement a sorting algorithm called insertion
 * sort, to work with our newly made linked list. A linked list is a linear
 * collection of data elements, called nodes. Each of those nodes are pointing
 * to the next node in the list with the help of a pointer. Each node consists
 * of a value and a reference to the next node in the list. Insertion sort works
 * as follows. Insertion sort compares the first two elements and places them in
 * ascending order. It then moves ahead and compares the second element of the
 * first comparison with a new element. This element will be compared with all
 * the elements in the sorted sub-list, until it has been sorted. This process
 * will be repeated for the entire list. Furthermore there will be extra
 * features added to the linked list like removing duplicates from the list.
 */

#include <ctype.h>
#include <getopt.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "list.h"

struct config {
    // Set to 1 if -u is specified, 0 otherwise.
    int remove_duplicates;

    // Set to 1 if -S is specified, 0 otherwise.
    int add_sum;

    // For the options with a number, 0 means that the option is not used.

    // Set to N if -s N is specified, 0 otherwise.
    int select_multiple;

    // Set to N if -x N is specified, 0 otherwise.
    int remove_multiple;

    // Set to N if -h N is specified, 0 otherwise.
    int show_first;

    // Set to N if -t N is specified, 0 otherwise.
    int show_last;

    // Set to 1 if -3 is specified, 0 otherwise.
    int scribble;
};

static int parse_options(struct config *cfg, int argc, char *argv[]);

/*
 * This function quits the program when a list operation ran out of memory.
 */
static void check_added(int result)
{
    if (result != 0) {
        perror("malloc");
        exit(1);
    }
}

/*
 * This function unlinks a node from the list, frees it and returns the node
 * that came after it.
 */
static struct node *delete_node(struct list *list, struct node *node)
{
    struct node *next = list_next(node);
    list_unlink_node(list, node);
    list_free_node(node);
    return next;
}

/*
 * This function removes duplicates from a sorted list. Equal numbers are next
 * to each other in a sorted list, so it is enough to compare each node with the
 * next one, and to delete the current node if they are equal.
 */
static void remove_duplicates(struct list *list)
{
    struct node *current = list_head(list);

    while (current != NULL && list_next(current) != NULL) {
        if (list_node_data(current) == list_node_data(list_next(current))) {
            current = delete_node(list, current);
        }
        else {
            current = list_next(current);
        }
    }
}

/*
 * This function quits the program because a number does not fit in a long long.
 */
static void number_too_large(void)
{
    fprintf(stderr, "Number or sum is too large, terminating.\n");
    exit(1);
}

/*
 * This function adds two numbers which are not negative. It quits the program
 * if the result does not fit in a long long.
 */
static long long checked_add(long long a, long long b)
{
    if (a > LLONG_MAX - b) {
        number_too_large();
    }
    return a + b;
}

/*
 * This function calculates the sum of all the numbers in the linked list.
 */
static long long calculate_sum(struct list *list)
{
    struct node *current = list_head(list);
    long long sum = 0;

    while (current != NULL) {
        sum = checked_add(sum, list_node_data(current));
        current = list_next(current);
    }
    return sum;
}

/*
 * This function reads the next number from the input. All characters which are
 * not a digit only separate the numbers, this includes the minus sign. It
 * returns 1 if a number was read and 0 if the input has ended.
 */
static int read_number(long long *number)
{
    int c = getchar();
    while (c != EOF && !isdigit(c)) {
        c = getchar();
    }
    if (c == EOF) {
        return 0;
    }

    *number = 0;
    while (c != EOF && isdigit(c)) {
        // Check the multiplication by 10 first, then the addition.
        if (*number > LLONG_MAX / 10) {
            number_too_large();
        }
        *number = checked_add(*number * 10, c - '0');
        c = getchar();
    }
    return 1;
}

/*
 * This function takes a number as input and continues to delete every single
 * node which is not a multiple of this number. Meaning if a number in the list
 * can not be divided by the input number then it will be deleted from the list.
 */
static void select_multiple(struct list *list, int num)
{
    struct node *current = list_head(list);

    while (current != NULL) {
        if ((list_node_data(current) % num) == 0) {
            current = list_next(current);
        }
        else {
            current = delete_node(list, current);
        }
    }
}

/*
 * This function does the exact opposite of select_multiple(). This function
 * will only delete numbers which are a multiple of the input number given to
 * the function.
 */
static void remove_multiple(struct list *list, int num)
{
    struct node *current = list_head(list);

    while (current != NULL) {
        if ((list_node_data(current) % num) != 0) {
            current = list_next(current);
        }
        else {
            current = delete_node(list, current);
        }
    }
}

/*
 * This function quits the program if the list does not have `num` nodes to
 * show.
 */
static void check_show_count(struct list *list, int num)
{
    if (num < 0 || num > list_length(list)) {
        fprintf(stderr, "Input number was negative or longer than list, "
                        "terminating.\n");
        list_cleanup(list);
        exit(1);
    }
}

/*
 * This function deletes all nodes except the first `num` nodes of the list.
 */
static void show_first(struct list *list, int num)
{
    check_show_count(list, num);

    struct node *current = list_head(list);
    for (int i = 0; i < num; i++) {
        current = list_next(current);
    }
    while (current != NULL) {
        current = delete_node(list, current);
    }
}

/*
 * This function deletes all nodes except the last `num` nodes of the list.
 */
static void show_last(struct list *list, int num)
{
    check_show_count(list, num);

    struct node *current = list_head(list);
    for (int i = list_length(list) - num; i > 0; i--) {
        current = delete_node(list, current);
    }
}

/*
 * This function replaces every 42, 51 and 69 in the list with 666. The list has
 * no function to change the number in a node. Instead a new node is made at the
 * head of the list, moved to just before the node with the old number, and then
 * the old node is deleted.
 */
static void scribble(struct list *list)
{
    struct node *current = list_head(list);

    while (current != NULL) {
        long long data = list_node_data(current);

        if (data == 42 || data == 51 || data == 69) {
            check_added(list_add(list, 666));
            struct node *new_node = list_head(list);
            list_unlink_node(list, new_node);
            list_insert_before(list, new_node, current);
            current = delete_node(list, current);
        }
        else {
            current = list_next(current);
        }
    }
}

/*
 * This is the insertion sort algorithm. It works as follows, we add a new node
 * to the list which is placed at the head of the list. Then we iterate over the
 * already sorted nodes behind it, to find the last node which is not larger
 * than the new node. If there is no such node the new node is already in the
 * right place. Otherwise we unlink the new node and insert it after the node we
 * found.
 */
static void insertion_sort(struct list *list, long long new_data)
{
    check_added(list_add(list, new_data));

    struct node *new_node = list_head(list);
    struct node *previous = NULL;
    struct node *current = list_next(new_node);

    while (current != NULL && list_node_data(current) <= new_data) {
        previous = current;
        current = list_next(current);
    }
    if (previous != NULL) {
        list_unlink_node(list, new_node);
        list_insert_after(list, new_node, previous);
    }
}

/*
 * This function applies the options which were given on the command line. The
 * order is fixed and does not depend on the order of the options. Only the sum
 * is not handled here, because main() prints it after the list.
 */
static void check_options(struct config cfg, struct list *list)
{
    if (cfg.remove_duplicates) {
        remove_duplicates(list);
    }
    if (cfg.remove_multiple) {
        remove_multiple(list, cfg.remove_multiple);
    }
    if (cfg.select_multiple) {
        select_multiple(list, cfg.select_multiple);
    }
    if (cfg.show_first) {
        show_first(list, cfg.show_first);
    }
    if (cfg.show_last) {
        show_last(list, cfg.show_last);
    }
    if (cfg.scribble) {
        scribble(list);
    }
}

/*
 * The main function inserts every number from the input into the sorted list.
 * After the input has ended the options are applied and the list is printed.
 * The sum is calculated before the options remove any numbers and printed after
 * the list, so it is always the sum of the entire input.
 */
int main(int argc, char *argv[])
{
    struct config cfg;
    if (parse_options(&cfg, argc, argv) != 0) {
        return 1;
    }

    struct list *list = list_init();
    if (list == NULL) {
        perror("malloc");
        return 1;
    }

    long long number;
    while (read_number(&number)) {
        insertion_sort(list, number);
    }

    long long sum = cfg.add_sum ? calculate_sum(list) : 0;
    check_options(cfg, list);
    list_print(list);
    if (cfg.add_sum) {
        printf("%lld\n", sum);
    }

    list_cleanup(list);

    return 0;
}

/*
 * This function stores the command line options in `cfg`. It returns 0 if
 * successful, and 1 if the options are invalid.
 */
static int parse_options(struct config *cfg, int argc, char *argv[])
{
    memset(cfg, 0, sizeof(struct config));
    int c;
    while ((c = getopt(argc, argv, "uSs:x:h:t:3")) != -1) {
        switch (c) {
        case 'u':
            cfg->remove_duplicates = 1;
            break;
        case 'S':
            cfg->add_sum = 1;
            break;
        case '3':
            cfg->scribble = 1;
            break;
        case 's':
            cfg->select_multiple = atoi(optarg);
            break;
        case 'x':
            cfg->remove_multiple = atoi(optarg);
            break;
        case 'h':
            cfg->show_first = atoi(optarg);
            break;
        case 't':
            cfg->show_last = atoi(optarg);
            break;
        default:
            fprintf(stderr, "invalid option: -%c\n", optopt);
            return 1;
        }
    }
    if (cfg->show_first != 0 && cfg->show_last != 0) {
        fprintf(stderr, "cannot specify both -h and -t\n");
        return 1;
    }
    return 0;
}
