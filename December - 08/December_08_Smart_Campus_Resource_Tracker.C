#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int n;
    scanf("%d", &n);

    long long *registrations = malloc((size_t)n * sizeof(long long));
    if (registrations == NULL) return 1;

    long long sum = 0;
    for (int i = 0; i < n; i++)
    {
        scanf("%lld", &registrations[i]);
        sum += registrations[i];
        printf("%s%lld", (i == 0 ? "" : " "), sum);
    }
    printf("\n");

    free(registrations);
    return 0;
}
