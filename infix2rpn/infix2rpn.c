/*
 * This is a conversion program that converts between two notational systems
 * for mathematical expressions. This program converts to the reverse-polish
 * notation with the help of a stack API. A feature of the reverse-polish
 * notation is that it places operators to the right of their operands. A stack
 * is an abstract data type which works with a Last In, First Out principle.
 * There are two principal operations push, which adds an element to the
 * collection, and pop, which removes the most recently added element from the
 * stack.
 */

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "stack.h"

/*
 * This function returns the precedence level of a character, a higher level
 * binds more tightly. Letters are functions, and '~' is the negation of a
 * single operand. Everything above level 1 is an operator that goes onto the
 * stack. Digits are operands, their level 1 only tells them apart from the
 * other characters. Parentheses, spaces and the -1 of an empty stack get level
 * 0, so that an operator never pops past them.
 */
static int precedenceLevel(int character)
{
    if (isalpha(character)) {
        return 6;
    }
    else if (character == '~') {
        return 5;
    }
    else if (character == '^') {
        return 4;
    }
    else if (character == '*' || character == '/') {
        return 3;
    }
    else if (character == '+' || character == '-') {
        return 2;
    }
    else if (isdigit(character)) {
        return 1;
    }
    else {
        return 0;
    }
}

/*
 * This function validates the input. It goes through the entire input string
 * and checks whether all input is a valid arithmetic or alphabetic character.
 * It returns 0 if the input is valid and 1 otherwise.
 */
static int validInput(const char *input)
{
    for (const char *p = input; *p != '\0'; p++) {
        if (!isalnum((unsigned char)*p) && strchr("~^*/+-() ", *p) == NULL) {
            fprintf(stderr, "This string contains invalid input.\n");
            return 1;
        }
    }
    return 0;
}

/*
 * This function checks whether every parenthesis in the input string has a
 * partner. This is not part of the validInput() function since parentheses are
 * valid input. It returns 0 if the parentheses match. The input is invalid when
 * a right parenthesis comes before its left one, or when the amount of left and
 * right parentheses is not the same.
 */
static int countingParentheses(const char *input)
{
    int count = 0;
    for (const char *p = input; *p != '\0'; p++) {
        if (*p == '(') {
            count++;
        }
        else if (*p == ')' && --count < 0) {
            break;
        }
    }
    if (count != 0) {
        fprintf(stderr, "Mismatched parentheses, quitting program.\n");
        return 1;
    }
    return 0;
}

/*
 * This function pushes a character onto the stack, and quits the program if the
 * expression is nested too deeply to fit.
 */
static void pushOrQuit(struct stack *s, int character)
{
    if (stack_push(s, character) != 0) {
        fprintf(stderr, "Expression too complex, quitting program.\n");
        stack_cleanup(s);
        exit(1);
    }
}

/*
 * This function empties the entire stack. This is needed when the algorithm is
 * done going through the entire input string. There can still be operators
 * on the stack which need to be printed.
 */
static void emptyStack(struct stack *s)
{
    while (!stack_empty(s)) {
        printf(" %c", stack_pop(s));
    }
}

/*
 * This is the Shunting-yard algorithm, invented by Edsger Dijkstra. It reads
 * the input from left to right and works as follows:
 *
 * - A digit is printed immediately.
 * - An operator first pops and prints all operators on top of the stack which
 *   have the same or a higher precedence, since those must be applied first.
 *   Then it is pushed onto the stack itself.
 *   This makes every operator left-associative.
 * - A left parenthesis is pushed onto the stack. It stops the popping above, so
 *   the expression inside the parentheses is handled on its own.
 * - A right parenthesis pops and prints everything until the matching left
 *   parenthesis, which is removed without being printed.
 *
 * At the end the operators that are left on the stack are printed. The
 * parentheses in the input must match, see countingParentheses().
 */
static void shuntingYard(struct stack *s, const char *input)
{
    for (const char *p = input; *p != '\0'; p++) {
        int character = (unsigned char)*p;
        int precedence = precedenceLevel(character);

        if (precedence > 1) {
            while (precedence <= precedenceLevel(stack_peek(s))) {
                printf(" %c", stack_pop(s));
            }
            // Digits are printed without a space in between, so that numbers
            // can have more than one digit. The operator separates the
            // operands.
            putchar(' ');
            pushOrQuit(s, character);
        }
        else if (character == '(') {
            pushOrQuit(s, character);
        }
        else if (character == ')') {
            while (stack_peek(s) != '(') {
                printf(" %c", stack_pop(s));
            }
            stack_pop(s); // Remove the left parenthesis.
        }
        else if (precedence == 1) {
            putchar(character);
        }
    }
    emptyStack(s);

    printf("\n");
}

/*
 * This is the main function of the program. Here the input variable and stack s
 * are initialised. If there is only valid input in the input string and the
 * parentheses match, then the algorithm is called upon. At the end the stats
 * are printed with stack_cleanup which also deallocates the memory that was
 * previously allocated by malloc.
 */
int main(int argc, char *argv[])
{
    if (argc != 2) {
        printf("usage: %s \"infix_expr\"\n", argv[0]);
        return 1;
    }

    const char *input = argv[1];
    struct stack *s = stack_init();
    if (s == NULL) {
        perror("malloc");
        return 1;
    }

    int invalid = validInput(input) != 0 || countingParentheses(input) != 0;
    if (!invalid) {
        shuntingYard(s, input);
    }
    stack_cleanup(s);

    return invalid;
}
