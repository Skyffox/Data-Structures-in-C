#ifndef PRIOQ_H
#define PRIOQ_H

#include "array.h"

struct heap {
    struct array *array;
    // Return a positive number if a > b, a negative number if a < b and 0 if
    // they are equal. The smallest element is the first one to be popped.
    int (*compare)(const void *, const void *);
};

typedef struct heap prioq;

// return pointer to empty prioq on success, NULL on error
prioq *prioq_init(int (*compare)(const void *, const void *));

// return the size of priority queue.
int prioq_size(prioq *h);

// free all elements with free_func (or free() if it is NULL) and the queue
// itself. return 0 on success, something else on error
int prioq_cleanup(prioq *h, void free_func(void *));

// return 0 on success, something else on error
int prioq_insert(prioq *h, void *p);

// return pointer to top element on success, NULL on error
void *prioq_pop(prioq *h);

#endif
