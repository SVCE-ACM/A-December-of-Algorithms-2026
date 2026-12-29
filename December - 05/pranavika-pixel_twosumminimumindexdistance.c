
#include <stdio.h>

#define SIZE 262144

long long keys[SIZE];
int values[SIZE];
int used[SIZE];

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

void insert(long long key, int index)
{
    int p = hash(key);

    while (used[p] && keys[p] != key)
        p = (p + 1) & (SIZE - 1);

    if (!used[p]) {
        used[p] = 1;
        keys[p] = key;
        values[p] = index;
    }
    else if (index < values[p]) {
        values[p] = index;
    }
}

int find(long long key)
{
    int p = hash(key);

    while (used[p]) {
        if (keys[p] == key)
            return values[p];

        p = (p + 1) & (SIZE - 1);
    }

    return -1;
}

int main()
{
    int n, D;
    long long T;
    int a[100000];

    scanf("%d %lld %d", &n, &T, &D);

    for (int i = 0; i < n; i++)
        scanf("%d", &a[i]);

    for (int j = D; j < n; j++) {

        insert(a[j - D], j - D);

        int i = find(T - a[j]);

        if (i != -1) {
            printf("%d %d\n", i, j);
            return 0;
        }
    }

    printf("-1 -1\n");

    return 0;
}
