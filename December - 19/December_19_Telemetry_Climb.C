#include <stdio.h>
#include <stdlib.h>

#define MOD 1000000007LL

int main(void)
{
    int n;
    scanf("%d", &n);

    long long *a = malloc((size_t)n * sizeof(long long));
    int *length = malloc((size_t)n * sizeof(int));
    long long *count = malloc((size_t)n * sizeof(long long));

    if (!a || !length || !count)
    {
        free(a);
        free(length);
        free(count);
        return 1;
    }

    for (int i = 0; i < n; i++)
        scanf("%lld", &a[i]);

    int longest = 0;

    for (int i = 0; i < n; i++)
    {
        length[i] = 1;
        count[i] = 1;

        for (int j = 0; j < i; j++)
        {
            if (a[j] < a[i])
            {
                if (length[j] + 1 > length[i])
                {
                    length[i] = length[j] + 1;
                    count[i] = count[j];
                }
                else if (length[j] + 1 == length[i])
                {
                    count[i] = (count[i] + count[j]) % MOD;
                }
            }
        }

        if (length[i] > longest)
            longest = length[i];
    }

    long long total = 0;
    for (int i = 0; i < n; i++)
        if (length[i] == longest)
            total = (total + count[i]) % MOD;

    printf("%d %lld\n", longest, total);

    free(a);
    free(length);
    free(count);
    return 0;
}
