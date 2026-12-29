#include <stdio.h>
#include <string.h>

#define MAXN 5001
#define HASH 16384
#define MOD 1000000007

char start[11], target[11];
char words[MAXN][11];

int table[HASH];
int dist[MAXN][11];
long long ways[MAXN][11];

typedef struct {
    int node, last;
} State;

State queue[MAXN * 11];

unsigned long long hashWord(char *s)
{
    unsigned long long h = 5381;

    while (*s)
        h = h * 33 + (unsigned char)*s++;

    return h;
}

int findWord(char *s)
{
    int p = hashWord(s) & (HASH - 1);

    while (table[p] != 0) {
        int id = table[p] - 1;

        if (strcmp(words[id], s) == 0)
            return id;

        p = (p + 1) & (HASH - 1);
    }

    return -1;
}

int main()
{
    int n;
    scanf("%10s %10s", start, target);
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        scanf("%10s", words[i]);

        int p = hashWord(words[i]) & (HASH - 1);

        while (table[p] != 0)
            p = (p + 1) & (HASH - 1);

        table[p] = i + 1;
    }

    int targetId = findWord(target);

    if (targetId == -1) {
        printf("-1 0");
        return 0;
    }

    for (int i = 0; i <= n; i++)
        for (int j = 0; j <= 10; j++)
            dist[i][j] = -1, ways[i][j] = 0;

    int front = 0, rear = 0;
    int startId = n;

    dist[startId][0] = 0;
    ways[startId][0] = 1;

    queue[rear++] = (State){startId, -1};

    int L = strlen(start);
    int best = -1;

    while (front < rear) {
        State cur = queue[front++];

        int d = dist[cur.node][cur.last + 1];

        if (best != -1 && d >= best)
            continue;

        char candidate[11];

        if (cur.node == startId)
            strcpy(candidate, start);
        else
            strcpy(candidate, words[cur.node]);

        for (int p = 0; p < L; p++) {
            if (p == cur.last)
                continue;

            char old = candidate[p];

            for (char ch = 'a'; ch <= 'z'; ch++) {
                if (ch == old)
                    continue;

                candidate[p] = ch;

                int next = findWord(candidate);

                if (next == -1)
                    continue;

                int nd = d + 1;

                if (next == targetId && best == -1)
                    best = nd;

                if (dist[next][p + 1] == -1) {
                    dist[next][p + 1] = nd;
                    ways[next][p + 1] =
                        ways[cur.node][cur.last + 1];

                    queue[rear++] = (State){next, p};
                }
                else if (dist[next][p + 1] == nd) {
                    ways[next][p + 1] =
                        (ways[next][p + 1] +
                         ways[cur.node][cur.last + 1]) % MOD;
                }
            }

            candidate[p] = old;
        }
    }

    long long total = 0;

    for (int p = 0; p < L; p++) {
        if (dist[targetId][p + 1] == best)
            total = (total + ways[targetId][p + 1]) % MOD;
    }

    if (best == -1)
        printf("-1 0");
    else
        printf("%d %lld", best, total);

    return 0;
}