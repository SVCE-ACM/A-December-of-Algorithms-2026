#include <stdio.h>

#define SIZE 524288

long long keys[SIZE];
long long freq[SIZE];

int hash(long long x)
{
    unsigned long long h = (unsigned long long)x;
    h ^= h >> 30;
    h *= 0xbf58476d1ce4e5b9ULL;
    h ^= h >> 27;
    h *= 0x94d049bb133111ebULL;
    h ^= h >> 31;

    return h & (SIZE - 1);
}

int main()
{
    int n;
    long long k, prefix = 0, answer = 0;

    scanf("%d %lld", &n, &k);

    int pos = hash(0);

    while (freq[pos] != 0)
        pos = (pos + 1) & (SIZE - 1);

    keys[pos] = 0;
    freq[pos] = 1;

    for (int i = 0; i < n; i++)
    {
        int x;
        scanf("%d", &x);

        prefix += x;

        long long needed = prefix - k;
        pos = hash(needed);

        while (freq[pos] != 0 && keys[pos] != needed)
            pos = (pos + 1) & (SIZE - 1);

        if (freq[pos] != 0)
            answer += freq[pos];

        pos = hash(prefix);

        while (freq[pos] != 0 && keys[pos] != prefix)
            pos = (pos + 1) & (SIZE - 1);

        if (freq[pos] == 0)
            keys[pos] = prefix;

        freq[pos]++;
    }

    printf("%lld", answer);

    return 0;
}