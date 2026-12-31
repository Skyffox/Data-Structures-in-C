/*
 * A heap is a specialized tree-based data structure. A heap can be classified
 * further as either a max heap or min heap. In a max heap, the keys of parent
 * nodes are always greater than or equal to those of the children and the
 * highest key is in the root node. The opposite holds for a min heap.
 * The heap is an efficient implementation of an abstract data type
 * called a priority queue.
 *
 * This file implements a min heap: the element for which the compare function
 * gives the lowest result is in the root. The heap is stored in an array, level
 * by level, with the root at index 0. The children of the node at index i are
 * at 2 * i + 1 and 2 * i + 2, and its parent is at (i - 1) / 2.
 */

#include <stdlib.h>

#include "array.h"
#include "prioq.h"

/* Return pointer to empty prioq on success, NULL on error. */
prioq *prioq_init(int (*compare)(const void *, const void *))
{
    struct heap *h = malloc(sizeof(struct heap));
    if (!h) {
        return NULL;
    }
    h->array = array_init(1);
    if (!h->array) {
        free(h);
        return NULL;
    }
    h->compare = compare;
    return h;
}

/* Return the size of priority queue. */
int prioq_size(prioq *h)
{
    return array_size(h->array);
}

/* Cleanup heap datastructure, return 0 if successful and 1 otherwise. */
int prioq_cleanup(prioq *h, void free_func(void *))
{
    if (h) {
        array_cleanup(h->array, free_func);
        free(h);
        return 0;
    }
    return 1;
}

/* This function swaps the elements at the two given indices. */
static void swap(struct heap *h, int first_index, int second_index)
{
    void *temp = array_get(h->array, first_index);
    array_set(h->array, first_index, array_get(h->array, second_index));
    array_set(h->array, second_index, temp);
}

/*
 * This function moves the element at the given index up to its place in the
 * heap. As long as the element is smaller than its parent they are swapped.
 */
static void up_heap(struct heap *h, int index)
{
    if (index == 0) {
        return;
    }
    int parentindex = (index - 1) / 2;
    if (h->compare(array_get(h->array, index),
                   array_get(h->array, parentindex)) < 0) {
        swap(h, index, parentindex);
        up_heap(h, parentindex);
    }
}

/*
 * This function moves the element at the given index down to its place in the
 * heap. As long as the element is larger than its smallest child they are
 * swapped. The smallest child has to be the one that moves up, because it
 * becomes the parent of the other child.
 */
static void down_heap(struct heap *h, int index)
{
    int smallest = index * 2 + 1;
    void *left_child = array_get(h->array, smallest);
    void *right_child = array_get(h->array, smallest + 1);

    // The last level is filled from the left, so there is no right child
    // either.
    if (!left_child) {
        return;
    }
    if (right_child && h->compare(left_child, right_child) >= 0) {
        smallest++;
    }
    if (h->compare(array_get(h->array, index), array_get(h->array, smallest)) >
        0) {
        swap(h, index, smallest);
        down_heap(h, smallest);
    }
}

/*
 * This function adds an element to the bottom level of the heap, which is then
 * moved to the right place by the up_heap() function. Return 0 on success,
 * something else on error.
 */
int prioq_insert(prioq *h, void *p)
{
    if (array_append(h->array, p) != 0) {
        return -1;
    }
    up_heap(h, array_size(h->array) - 1);
    return 0;
}

/*
 * This function removes the root of the heap and returns it, or returns NULL if
 * the heap is empty. The root is first swapped with the last element, since
 * only the last element can be removed from the array. Then the down_heap()
 * function moves the new root to the right place.
 */
void *prioq_pop(prioq *h)
{
    if (array_size(h->array) == 0) {
        return NULL;
    }
    swap(h, 0, array_size(h->array) - 1);
    void *element = array_pop(h->array);
    down_heap(h, 0);

    return element;
}
