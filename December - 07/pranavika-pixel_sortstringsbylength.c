
#include <stdio.h>
#include <string.h>

#define MAX 100005

char words[MAX][101];
char sorted[MAX][101];
int count[101], position[101];

int main()
{
    int n;
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        scanf("%100s", words[i]);
        count[strlen(words[i])]++;
    }

    int sum = 0;

    for (int i = 0; i <= 100; i++) {
        position[i] = sum;
        sum += count[i];
    }

    for (int i = 0; i < n; i++) {
        int len = strlen(words[i]);
        strcpy(sorted[position[len]++], words[i]);
    }

    for (int i = 0; i < n; i++) {
        printf("%s", sorted[i]);

        if (i < n - 1)
            printf(" ");
    }

    return 0;
}
