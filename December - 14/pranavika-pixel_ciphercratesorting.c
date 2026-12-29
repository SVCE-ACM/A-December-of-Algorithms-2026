#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    char word[101];
    char key[101];
} Word;

Word a[10000];

int compareChar(const void *x, const void *y)
{
    return (*(char *)x - *(char *)y);
}

int compareWord(const void *x, const void *y)
{
    return strcmp(((Word *)x)->key, ((Word *)y)->key);
}

int main()
{
    int n;
    scanf("%d", &n);

    for (int i = 0; i < n; i++)
    {
        scanf("%100s", a[i].word);

        strcpy(a[i].key, a[i].word);
        qsort(a[i].key, strlen(a[i].key), sizeof(char), compareChar);
    }

    qsort(a, n, sizeof(Word), compareWord);

    int groups = 0, largest = 0, count = 0;

    for (int i = 0; i < n; i++)
    {
        if (i == 0 || strcmp(a[i].key, a[i - 1].key) != 0)
        {
            groups++;
            count = 1;
        }
        else
        {
            count++;
        }

        if (count > largest)
            largest = count;
    }

    printf("%d %d", groups, largest);

    return 0;
}