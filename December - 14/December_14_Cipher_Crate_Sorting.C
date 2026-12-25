#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_N 10000
#define MAX_LEN 101

typedef struct
{
    char key[MAX_LEN];
} WordKey;

int compareChar(const void *a, const void *b)
{
    return (*(const char *)a) - (*(const char *)b);
}

int compareKey(const void *a, const void *b)
{
    return strcmp(((const WordKey *)a)->key,
                  ((const WordKey *)b)->key);
}

int main(void)
{
    int n;
    scanf("%d", &n);

    WordKey *keys = malloc((size_t)n * sizeof(WordKey));
    if (keys == NULL) return 1;

    for (int i = 0; i < n; i++)
    {
        scanf("%100s", keys[i].key);
        qsort(keys[i].key, strlen(keys[i].key), sizeof(char), compareChar);
    }

    qsort(keys, n, sizeof(WordKey), compareKey);

    int groups = 0;
    int largest = 0;
    int current = 0;

    for (int i = 0; i < n; i++)
    {
        if (i == 0 || strcmp(keys[i].key, keys[i - 1].key) != 0)
        {
            if (current > largest) largest = current;
            groups++;
            current = 1;
        }
        else
        {
            current++;
        }
    }

    if (current > largest) largest = current;

    printf("%d %d\n", groups, largest);
    free(keys);
    return 0;
}
