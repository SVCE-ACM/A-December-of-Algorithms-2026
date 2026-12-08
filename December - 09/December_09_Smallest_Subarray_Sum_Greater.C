#include <stdio.h>

int main(void)
{
    int n;
    long long x;
    scanf("%d %lld", &n, &x);

    int arr[100000];
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    int left = 0;
    long long sum = 0;
    int best = n + 1;

    for (int right = 0; right < n; right++)
    {
        sum += arr[right];

        while (sum > x)
        {
            int length = right - left + 1;
            if (length < best)
                best = length;

            sum -= arr[left];
            left++;
        }
    }

    printf("%d\n", best == n + 1 ? 0 : best);
    return 0;
}
