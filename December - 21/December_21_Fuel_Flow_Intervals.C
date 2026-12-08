#include <stdio.h>
#include <stdlib.h>

#define TABLE_SIZE (1 << 20)

typedef struct {
    long long key;
    long long value;
    int used;
} Entry;

unsigned long long hashKey(long long x)
{
    unsigned long long z = (unsigned long long)x;
    z ^= z >> 30;
    z *= 0xbf58476d1ce4e5b9ULL;
    z ^= z >> 27;
    z *= 0x94d049bb133111ebULL;
    z ^= z >> 31;
    return z & (TABLE_SIZE - 1);
}

Entry table[TABLE_SIZE];

Entry *findEntry(long long key)
{
    unsigned long long i = hashKey(key);
    while (table[i].used && table[i].key != key)
        i = (i + 1) & (TABLE_SIZE - 1);

    if (!table[i].used)
    {
        table[i].used = 1;
        table[i].key = key;
        table[i].value = 0;
    }
    return &table[i];
}

int main(void)
{
    int n;
    long long k, prefix = 0, answer = 0;
    scanf("%d %lld", &n, &k);

    findEntry(0)->value = 1;

    for (int i = 0; i < n; i++)
    {
        long long value;
        scanf("%lld", &value);
        prefix += value;

        Entry *wanted = findEntry(prefix - k);
        answer += wanted->value;

        findEntry(prefix)->value++;
    }

    printf("%lld\n", answer);
    return 0;
}
