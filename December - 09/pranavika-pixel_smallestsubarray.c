#include <stdio.h>

int main()
{
    int n, x, a[100000];

    scanf("%d %d", &n, &x);

    for (int i = 0; i < n; i++)
        scanf("%d", &a[i]);

    int left = 0, min = n + 1;
    long long sum = 0;

    for (int right = 0; right < n; right++)
    {
        sum += a[right];

        while (sum > x)
        {
            int len = right - left + 1;

            if (len < min)
                min = len;

            sum -= a[left];
            left++;
        }
    }

    if (min == n + 1)
        printf("0");
    else
        printf("%d", min);

    return 0;
}