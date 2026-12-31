#include "stack.h"
#include <stdio.h>
#include <stdlib.h>

#define STACK_SIZE 100

struct stack {
    int data[STACK_SIZE];
    int pointer; // Index of the top item, -1 if the stack is empty.

    // Statistics, printed by stack_cleanup().
    int pushCount;
    int popCount;
    int max_size;
};

/* Return a pointer to a stack data structure.
 * Size of stack is fixed. */
struct stack *stack_init(void)
{
    struct stack *s = malloc(sizeof(struct stack));
    if (s == NULL) {
        return NULL;
    }
    s->pointer = -1;
    s->popCount = 0;
    s->pushCount = 0;
    s->max_size = 0;

    return s;
}

/* Cleanup stack.
 * Also prints the statistics. */
void stack_cleanup(struct stack *s)
{
    fprintf(stderr, "stats %d %d %d\n", s->pushCount, s->popCount, s->max_size);
    free(s);
}

/* Push character onto the stack.
 * Return 0 if successful, 1 otherwise. */
int stack_push(struct stack *stack, int c)
{
    if (stack->pointer < STACK_SIZE - 1) {
        stack->pointer += 1;
        stack->data[stack->pointer] = c;

        if (stack->pointer + 1 > stack->max_size) {
            stack->max_size = stack->pointer + 1;
        }
        stack->pushCount++;
        return 0;
    }
    return 1;
}

/* Pop character from stack and return it.
 * Return top character if successful, -1 otherwise. */
int stack_pop(struct stack *stack)
{
    if (stack_empty(stack)) {
        return -1;
    }
    stack->popCount++;
    return stack->data[stack->pointer--];
}

/* Return top of item from stack. Leave stack unchanged.
 * Return top character if successful, -1 if stack is empty. */
int stack_peek(struct stack *stack)
{
    if (stack_empty(stack)) {
        return -1;
    }
    return stack->data[stack->pointer];
}

/* Return 1 if stack is empty, 0 otherwise. */
int stack_empty(struct stack *stack)
{
    return stack->pointer < 0;
}
