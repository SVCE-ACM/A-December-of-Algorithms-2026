
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXN 5000
#define MAXL 10
#define MAXREF (MAXN * MAXL)
#define MAXSTATES ((MAXN + 1) * (MAXL + 1))
#define MOD 1000000007

typedef struct {
    char key[MAXL + 1];
    int pos;
    int word;
    int left;
    int right;
} PatternRef;

char words[MAXN + 1][MAXL + 1];
PatternRef refs[MAXREF];

int dist[MAXSTATES];
int ways[MAXSTATES];
int queue[MAXSTATES];

int N, L, refCount = 0;

/* Create a pattern by removing one character. */
void makePattern(const char *word, int pos, char *key) {
    int k = 0;

    for (int i = 0; i < L; i++) {
        if (i != pos) {
            key[k++] = word[i];
        }
    }

    key[k] = '\0';
}

/* Sort by position, then wildcard pattern, then word index. */
int cmpRef(const void *a, const void *b) {
    const PatternRef *x = (const PatternRef *)a;
    const PatternRef *y = (const PatternRef *)b;

    if (x->pos != y->pos)
        return x->pos - y->pos;

    int c = strcmp(x->key, y->key);

    if (c != 0)
        return c;

    return x->word - y->word;
}

/* Find the group matching (position, pattern). */
int findGroup(int pos, const char *key) {
    int low = 0;
    int high = refCount - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (refs[mid].pos < pos) {
            low = mid + 1;
        } else if (refs[mid].pos > pos) {
            high = mid - 1;
        } else {
            int c = strcmp(refs[mid].key, key);

            if (c < 0)
                low = mid + 1;
            else if (c > 0)
                high = mid - 1;
            else
                return mid;
        }
    }

    return -1;
}

int main(void) {
    char start[MAXL + 1];
    char target[MAXL + 1];

    scanf("%10s %10s", start, target);
    scanf("%d", &N);

    L = (int)strlen(start);

    if ((int)strlen(target) != L) {
        printf("-1 0\n");
        return 0;
    }

    int targetIndex = -1;

    for (int i = 0; i < N; i++) {
        scanf("%10s", words[i]);

        if (strcmp(words[i], target) == 0)
            targetIndex = i;
    }

    /* Target must exist in the dictionary. */
    if (targetIndex == -1) {
        printf("-1 0\n");
        return 0;
    }

    /* Zero moves are needed if start already equals target. */
    if (strcmp(start, target) == 0) {
        printf("0 1\n");
        return 0;
    }

    /*
       Build one reference for every dictionary word
       and every character position.
    */
    for (int i = 0; i < N; i++) {
        for (int p = 0; p < L; p++) {
            refs[refCount].pos = p;
            refs[refCount].word = i;

            makePattern(words[i], p, refs[refCount].key);

            refCount++;
        }
    }

    qsort(refs, refCount, sizeof(PatternRef), cmpRef);

    /*
       Find the boundaries of every equal-pattern group.
    */
    for (int i = 0; i < refCount;) {
        int j = i + 1;

        while (j < refCount &&
               refs[i].pos == refs[j].pos &&
               strcmp(refs[i].key, refs[j].key) == 0) {
            j++;
        }

        for (int k = i; k < j; k++) {
            refs[k].left = i;
            refs[k].right = j - 1;
        }

        i = j;
    }

    /*
       BFS state:
       (word index, previous changed position)

       Dictionary words: 0 to N-1
       Synthetic start word: N
       Previous position L means no previous move.
    */
    int stateCount = (N + 1) * (L + 1);

    for (int i = 0; i < stateCount; i++) {
        dist[i] = -1;
        ways[i] = 0;
    }

    int startState = N * (L + 1) + L;

    int front = 0;
    int rear = 0;

    dist[startState] = 0;
    ways[startState] = 1;

    queue[rear++] = startState;

    while (front < rear) {
        int state = queue[front++];

        int u = state / (L + 1);
        int previousPos = state % (L + 1);

        const char *currentWord =
            (u == N) ? start : words[u];

        /* Try every position except the previous one. */
        for (int p = 0; p < L; p++) {
            if (p == previousPos)
                continue;

            char key[MAXL + 1];

            makePattern(currentWord, p, key);

            int groupIndex = findGroup(p, key);

            if (groupIndex == -1)
                continue;

            int left = refs[groupIndex].left;
            int right = refs[groupIndex].right;

            /* Only inspect words in this matching group. */
            for (int r = left; r <= right; r++) {
                int v = refs[r].word;

                /* Do not allow an unchanged word. */
                if (strcmp(currentWord, words[v]) == 0)
                    continue;

                int nextState = v * (L + 1) + p;
                int nextDist = dist[state] + 1;

                if (dist[nextState] == -1) {
                    dist[nextState] = nextDist;
                    ways[nextState] = ways[state];

                    queue[rear++] = nextState;
                } else if (dist[nextState] == nextDist) {
                    ways[nextState] =
                        (ways[nextState] + ways[state]) % MOD;
                }
            }
        }
    }

    /* Find the shortest distance to the target. */
    int answerDist = -1;
    int answerWays = 0;

    for (int p = 0; p < L; p++) {
        int targetState = targetIndex * (L + 1) + p;

        if (dist[targetState] == -1)
            continue;

        if (answerDist == -1 ||
            dist[targetState] < answerDist) {
            answerDist = dist[targetState];
            answerWays = ways[targetState];
        } else if (dist[targetState] == answerDist) {
            answerWays =
                (answerWays + ways[targetState]) % MOD;
        }
    }

    if (answerDist == -1)
        printf("-1 0\n");
    else
        printf("%d %d\n", answerDist, answerWays);

    return 0;
}

