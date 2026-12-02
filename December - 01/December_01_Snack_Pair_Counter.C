#include <stdio.h>

int main(void)
{
    int n = 5;
    int points[5] = {3, 1, 2, 4, 2};
    int target = 5;
    int count = 0;

    for (int i = 0; i < n; i++)
    {
        for (int j = i + 2; j < n; j++)
        {
            if (points[i] + points[j] == target)
            {
                count++;
            }
        }
    }

    printf("%d\n", count);

    return 0;
}
