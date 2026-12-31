#include "list.h"
#include <stdio.h>
#include <stdlib.h>

/* Handle to list data structure. */
struct list {
    struct node *first;
};

/* Handle to list node. */
struct node {
    long long data;
    struct node *next;
};

/* Initialise a linked list and return a pointer to it. */
struct list *list_init(void)
{
    struct list *l = malloc(sizeof(struct list));
    if (l != NULL) {
        l->first = NULL;
    }
    return l;
}

/* Cleanup linked list data structure.
 * Return 0 if successful, 1 otherwise. */
int list_cleanup(struct list *l)
{
    struct node *current = list_head(l);
    struct node *temp;

    while (current != NULL) {
        temp = list_next(current);
        list_free_node(current);
        current = temp;
    }
    free(l);
    return 0;
}

/* Add item to the front of the list.
 * Return 0 if successful, 1 otherwise. */
int list_add(struct list *l, long long num)
{
    struct node *node = malloc(sizeof(struct node));
    if (node == NULL) {
        return 1;
    }
    node->data = num;
    node->next = l->first;
    l->first = node;

    return 0;
}

/* Print list l, one number per line. */
void list_print(struct list *l)
{
    for (struct node *n = l->first; n != NULL; n = n->next) {
        printf("%lld\n", n->data);
    }
}

/* Return the first node of the list or NULL if list is empty. */
struct node *list_head(struct list *l)
{
    return l->first;
}

/* Return the data element of the list node. */
long long list_node_data(struct node *n)
{
    return n->data;
}

/* Return a pointer to the next node in the list or NULL if
 * 'n' is the last node in the list. */
struct node *list_next(struct node *n)
{
    return n->next;
}

/* Return a pointer to the previous node in the list l or NULL if
 * 'n' is the first node in the list or not in the list at all. */
struct node *list_prev(struct list *l, struct node *n)
{
    struct node *current = l->first;
    if (current == n) {
        return NULL;
    }
    while (current != NULL && current->next != n) {
        current = current->next;
    }
    return current;
}

/* Unlink node n from list l.
 * Return 0 if n was successfully removed from list l,
 * return 1 if n is not in list l. */
int list_unlink_node(struct list *l, struct node *n)
{
    if (l->first == n) {
        l->first = n->next;
        n->next = NULL;
        return 0;
    }

    struct node *prev = list_prev(l, n);
    if (prev == NULL) {
        return 1;
    }
    prev->next = n->next;
    n->next = NULL;
    return 0;
}

/* Free node n. */
void list_free_node(struct node *n)
{
    free(n);
}

/* Insert node n after node m in list l. Node n must already be unlinked.
 * Return 0 if n was successfully inserted, 1 otherwise.  */
int list_insert_after(struct list *l, struct node *n, struct node *m)
{
    // The list itself does not change, since n never becomes the first node.
    (void)l;
    if (n->next != NULL) {
        return 1;
    }
    n->next = m->next;
    m->next = n;

    return 0;
}

/* Insert node n before node m in list l. Node n must already be unlinked.
 * Return 0 if n was successfully inserted, 1 otherwise.  */
int list_insert_before(struct list *l, struct node *n, struct node *m)
{
    // Only a node that is still linked can have a next node.
    if (n->next != NULL) {
        return 1;
    }
    if (l->first == m) {
        n->next = m;
        l->first = n;
        return 0;
    }

    struct node *prev = list_prev(l, m);
    if (prev == NULL) {
        return 1;
    }
    n->next = m;
    prev->next = n;
    return 0;
}

/* Return list length. */
int list_length(struct list *l)
{
    int length = 0;
    for (struct node *n = l->first; n != NULL; n = n->next) {
        length++;
    }
    return length;
}
