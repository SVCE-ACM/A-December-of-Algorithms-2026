#include <stdio.h>
#define SIZE 500003
long long key[SIZE], freq[SIZE];
int used[SIZE];
int main()
{
    int n, i, x, h;
    long long k, sum = 0, count = 0, target;
    scanf("%d %lld", &n, &k);
    used[0] = 1;
    key[0] = 0;
    freq[0] = 1;
    for(i = 0; i < n; i++)
    {
        scanf("%d", &x);
        sum = sum + x;
        target = sum - k;
        h = (target % SIZE + SIZE) % SIZE;
        while(used[h] && key[h] != target)
            h = (h + 1) % SIZE;
        if(used[h])
            count = count + freq[h];
        h = (sum % SIZE + SIZE) % SIZE;
        while(used[h] && key[h] != sum)
            h = (h + 1) % SIZE;
        used[h] = 1;
        key[h] = sum;
        freq[h]++;
    }
    printf("%lld", count);
    return 0;
}