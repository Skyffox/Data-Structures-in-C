/*
 * This program will manage queuing at a doctors office which does not take
 * appointments. It works as follows: patients arrive at the front door
 * in random order and enter the waiting area. Then every hour the doctor will
 * pick the first patient in alphabetic order. At the end of the day the
 * remaining patients will go home. A typical work day is 10 hours long.
 */

#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "prioq.h"

#define BUF_SIZE 1024
#define NAME_SIZE 42
#define TURNS_PER_DAY 10

static char buf[BUF_SIZE];

struct config {
    // Set to 1 if -y is specified, 0 otherwise. The patients are then treated
    // in order of age (youngest first) instead of name.
    int year;
};

static int parse_options(struct config *cfg, int argc, char *argv[]);

/* A struct that defines the properties a patient has, an age and a name. */
struct patient {
    int age;
    char name[NAME_SIZE];
};

/*
 * This function reads the patients who arrive in one hour, one per line, until
 * a dot or the end of the input is encountered. The function sscanf() reads the
 * name and age of the patient from the line, after which the patient is
 * inserted into the queue. Lines without a name are skipped, and
 * so is the part of a line that does not fit in the buffer.
 */
static void input(prioq *queue)
{
    while (fgets(buf, BUF_SIZE, stdin)) {
        // Skip the rest of a long line, it is not a new patient.
        if (strchr(buf, '\n') == NULL) {
            int c = getchar();
            while (c != EOF && c != '\n') {
                c = getchar();
            }
        }
        if (buf[0] == '.') {
            return;
        }

        struct patient new_patient = {0};

        // The width is NAME_SIZE - 1, to leave room for the '\0'.
        if (sscanf(buf, "%41s %d", new_patient.name, &new_patient.age) < 1) {
            continue;
        }

        struct patient *p = malloc(sizeof(struct patient));
        if (p == NULL) {
            perror("malloc");
            exit(EXIT_FAILURE);
        }
        *p = new_patient;
        if (prioq_insert(queue, p) != 0) {
            perror("prioq_insert");
            exit(EXIT_FAILURE);
        }
    }
}

/*
 * This function treats the first patient in the queue, meaning it removes the
 * patient and prints their name. Nothing happens if nobody is waiting.
 */
static void treat_patient(prioq *q)
{
    struct patient *p = prioq_pop(q);
    if (p == NULL) {
        return;
    }
    printf("%s\n", p->name);
    free(p);
}

/*
 * This function sends home the patients who are still waiting, in order of
 * priority. It prints their names and frees them.
 */
static void empty_queue(prioq *q)
{
    while (prioq_size(q) != 0) {
        struct patient *p = prioq_pop(q);
        printf("%s\n", p->name);
        free(p);
    }
}

/*
 * This function gives priority to the patient whose name comes first in the
 * alphabet.
 */
static int compare_str(const void *a, const void *b)
{
    const struct patient *first_patient = a;
    const struct patient *second_patient = b;

    return strcmp(first_patient->name, second_patient->name);
}

/*
 * This function gives priority to the youngest patient. The two comparisons
 * result in 1, 0 or -1. Subtracting the ages would be simpler, but can
 * overflow.
 */
static int compare_int(const void *a, const void *b)
{
    const struct patient *first_patient = a;
    const struct patient *second_patient = b;

    return (first_patient->age > second_patient->age) -
           (first_patient->age < second_patient->age);
}

/*
 * In the main function you initialise your heap and check whether flags have
 * been given to the program. Then for every hour the input is checked on how
 * many patients come in. Also after every hour a dot will be printed to mark
 * the end of the hour. When the day is over, after the tenth hour, every
 * patient will be forced to leave.
 */
int main(int argc, char *argv[])
{
    prioq *queue;
    struct config cfg;

    if (parse_options(&cfg, argc, argv) != 0) {
        return EXIT_FAILURE;
    }
    if (cfg.year) {
        queue = prioq_init(compare_int);
    }
    else {
        queue = prioq_init(compare_str);
    }

    if (queue == NULL) {
        perror("malloc");
        return EXIT_FAILURE;
    }

    for (int turn = 0; turn < TURNS_PER_DAY; turn++) {
        input(queue);
        treat_patient(queue);

        printf(".\n"); // End turn.
    }
    empty_queue(queue);
    prioq_cleanup(queue, NULL);

    return EXIT_SUCCESS;
}

/*
 * This function stores the command line options in `cfg`. It returns 0 if
 * successful, and 1 if the options are invalid.
 */
static int parse_options(struct config *cfg, int argc, char *argv[])
{
    memset(cfg, 0, sizeof(struct config));
    int c;
    while ((c = getopt(argc, argv, "y")) != -1) {
        switch (c) {
        case 'y':
            cfg->year = 1;
            break;
        default:
            fprintf(stderr, "invalid option: -%c\n", optopt);
            return 1;
        }
    }
    return 0;
}
