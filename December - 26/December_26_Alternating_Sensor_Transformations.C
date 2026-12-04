#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MOD 1000000007LL
#define MAXN 5000
#define MAXL 10

typedef struct { int word, pos; } PatternRef;

char words[MAXN + 1][MAXL + 1];
PatternRef refs[MAXN * MAXL];
int refCount = 0, L, N, targetIndex;

int cmpRef(const void *a, const void *b)
{
    const PatternRef *x = a, *y = b;
    int c = strcmp(words[x->word], words[y->word]);
    if (c) return c;
    return x->pos - y->pos;
}

/* Find all dictionary words differing from word at exactly position pos.
   This helper uses pattern groups constructed by wildcard comparison. */
int samePattern(int a, int b, int pos)
{
    for (int i = 0; i < L; i++)
        if (i != pos && words[a][i] != words[b][i]) return 0;
    return 1;
}

int main(void)
{
    char start[MAXL + 1], target[MAXL + 1];
    scanf("%10s %10s", start, target);
    scanf("%d", &N);

    for (int i = 0; i < N; i++) scanf("%10s", words[i]);
    L = (int)strlen(start);

    targetIndex = -1;
    for (int i = 0; i < N; i++)
        if (strcmp(words[i], target) == 0) targetIndex = i;

    if (targetIndex == -1) { printf("-1 0\n"); return 0; }

    strcpy(words[N], start);
    int states = (N + 1) * (L + 1);
    int *dist = malloc((size_t)states * sizeof(int));
    long long *ways = calloc((size_t)states, sizeof(long long));
    int *queue = malloc((size_t)states * sizeof(int));
    if (!dist || !ways || !queue) return 1;

    for (int i = 0; i < states; i++) dist[i] = -1;

    int startState = N * (L + 1) + L;
    int front = 0, back = 0;
    queue[back++] = startState;
    dist[startState] = 0;
    ways[startState] = 1;

    int best = -1;
    long long answer = 0;

    while (front < back)
    {
        int state = queue[front++];
        int w = state / (L + 1);
        int prev = state % (L + 1);
        int d = dist[state];

        if (best != -1 && d >= best) continue;

        for (int pos = 0; pos < L; pos++)
        {
            if (pos == prev) continue;

            for (int v = 0; v < N; v++)
            {
                if (v == w || words[v][pos] == words[w][pos]) continue;
                if (!samePattern(w, v, pos)) continue;

                int nextState = v * (L + 1) + pos;
                if (dist[nextState] == -1)
                {
                    dist[nextState] = d + 1;
                    ways[nextState] = ways[state];
                    queue[back++] = nextState;
                }
                else if (dist[nextState] == d + 1)
                {
                    ways[nextState] = (ways[nextState] + ways[state]) % MOD;
                }

                if (v == targetIndex)
                {
                    if (best == -1) best = d + 1;
                    if (d + 1 == best)
                        answer = (answer + ways[state]) % MOD;
                }
            }
        }
    }

    if (best == -1) printf("-1 0\n");
    else printf("%d %lld\n", best, answer);

    free(dist); free(ways); free(queue);
    return 0;
}
