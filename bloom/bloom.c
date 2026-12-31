/*
 * A Bloom filter is a space efficient probabilistic data structure. It is
 * used to test whether an element is a member of a set. False positives are
 * possible, meaning this data structure can only tell us whether an element
 * is possibly in a set or definitely not in a set. The more elements that are
 * added to the set, the larger the probability of false positives. An empty
 * Bloom filter is a bit array of 'm' bits, all set to 0. Then 'k' different
 * hash functions are defined, each of which maps to some set element of the
 * 'm' array positions. To add an element give it to each of the 'k' hash
 * functions to get 'k' array positions.
 */

#include <stdio.h>
#include <stdlib.h>

#include "bitvec.h"
#include "bloom.h"
#include "hash.h"

#define INITIAL_LINE_SIZE 128

/*
 * A line from the input, including the newline at the end. The text is not
 * terminated with a '\0'.
 */
struct line {
    char *text;
    size_t length;
    size_t capacity;
};

/*
 * This function adds a character to the line, and makes more room if necessary.
 * It returns 0 if successful and 1 otherwise.
 */
static int line_append(struct line *line, char c)
{
    if (line->length == line->capacity) {
        size_t capacity =
            line->capacity ? 2 * line->capacity : INITIAL_LINE_SIZE;
        char *text = realloc(line->text, capacity);
        if (!text) {
            return 1;
        }
        line->text = text;
        line->capacity = capacity;
    }
    line->text[line->length++] = c;
    return 0;
}

/*
 * This function replaces the line with the next line from the input, which can
 * have any length. If the last line of the input has no newline then it is
 * added, so that the line is equal to the same line elsewhere in the input. The
 * length is 0 when the input has ended. It returns 0 if successful and 1
 * otherwise.
 */
static int read_line(struct line *line)
{
    int c;

    line->length = 0;
    while ((c = getchar()) != EOF && c != '\n') {
        if (line_append(line, c) != 0) {
            return 1;
        }
    }
    if (c == EOF && line->length == 0) {
        return 0;
    }
    return line_append(line, '\n');
}

/*
 * This function frees the used hash array and bitvector array.
 */
static void bloom_free(struct vec *v, struct hashfunc *h)
{
    hash_free(h);
    bitvec_free(v);
}

/*
 * This is the actual Bloom filter. Every line is hashed with each of the hash
 * functions, which gives k positions in the bit vector. If at least one of
 * those bits is still 0 then the line is certainly new: it is printed and its
 * bits are set to 1. If all bits are 1 already then the line has probably
 * occurred before, or in rare cases other lines have set the same bits (a false
 * positive). At the end the number of lines read and printed are written to
 * stderr, from which you can calculate your false positivity rate.
 */
int bloom_function(size_t k, void *ks[k], size_t n)
{
    struct vec *v = bitvec_alloc(n);
    struct hashfunc *h = hash_alloc(k, ks);
    if (!v || !h) {
        fprintf(stderr, "could not allocate the Bloom filter\n");
        bloom_free(v, h);
        return 1;
    }

    struct line line = {0};
    int words_printed = 0, words_read = 0;
    int error;

    while ((error = read_line(&line)) == 0 && line.length > 0) {
        int is_new = 0;

        for (size_t i = 0; i < k; i++) {
            size_t index = hash(h, i, line.length, line.text) % n;
            bit val = 0;

            bitvec_get(v, index, &val);
            if (val == 0) {
                is_new = 1;
                bitvec_set(v, index, 1);
            }
        }
        if (is_new) {
            fwrite(line.text, 1, line.length, stdout);
            words_printed++;
        }
        words_read++;
    }
    if (error) {
        perror("realloc");
    }
    else {
        fprintf(stderr, "%d %d\n", words_read, words_printed);
    }
    free(line.text);
    bloom_free(v, h);
    return error;
}
