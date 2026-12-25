
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN   100      /* longest accepted word, in characters    */
#define MAX_WORDS 100000   /* sanity cap on n; raise it if a test needs */

/* scanf requires a literal field width - build it from MAX_LEN so the
 * buffer size and the format string cannot disagree. */
#define STR_(x) #x
#define STR(x)  STR_(x)
#define WORD_FMT "%" STR(MAX_LEN) "s"

#define SLOT ((size_t)MAX_LEN + 1)   /* bytes reserved per word, incl. '\0' */

/* Reads n whitespace-separated words into pool and counts how many words
 * have each length. Returns 0 on success, -1 if the input ran out early. */
static int read_words(char *pool, int n, int histogram[MAX_LEN + 1])
{
    for (int i = 0; i < n; ++i) {
        char *word = pool + (size_t)i * SLOT;
        if (scanf(WORD_FMT, word) != 1) {
            return -1;
        }
        ++histogram[strlen(word)];
    }
    return 0;
}

/* Stable counting sort of the word pointers by length: words of equal
 * length keep their input order, which is what the problem asks for. */
static void order_by_length(char *pool, int n,
                            const int histogram[MAX_LEN + 1],
                            char **order)
{
    int start[MAX_LEN + 1];
    int next = 0;

    for (int len = 0; len <= MAX_LEN; ++len) {
        start[len] = next;          /* first free output slot for this length */
        next += histogram[len];
    }

    for (int i = 0; i < n; ++i) {
        char *word = pool + (size_t)i * SLOT;
        order[start[strlen(word)]++] = word;
    }
}

/* Single pass over the sorted array; a separator is never left dangling. */
static void print_words(char *const *order, int n)
{
    for (int i = 0; i < n; ++i) {
        if (i > 0) {
            putchar(' ');
        }
        fputs(order[i], stdout);
    }
    putchar('\n');
}

int main(void)
{
    int n;
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX_WORDS) {
        return EXIT_SUCCESS;        /* nothing to sort, nothing to print */
    }

    char *pool   = (char *)malloc((size_t)n * SLOT);
    char **order = (char **)malloc((size_t)n * sizeof *order);
    int histogram[MAX_LEN + 1] = {0};

    if (!pool || !order) {
        free(pool);
        free(order);
        return EXIT_FAILURE;
    }

    if (read_words(pool, n, histogram) != 0) {
        free(pool);
        free(order);
        return EXIT_FAILURE;
    }

    order_by_length(pool, n, histogram, order);
    print_words(order, n);

    free(order);
    free(pool);
    return EXIT_SUCCESS;
}
