#include <stdio.h>

int main(void)
{
    long long num;
    scanf("%lld", &num);

    while (num >= 10)
    {
        long long sum = 0;

        while (num > 0)
        {
            sum += num % 10;
            num /= 10;
        }

        num = sum;
    }

    printf("%lld\n", num);
    return 0;
}
