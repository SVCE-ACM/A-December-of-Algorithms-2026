#include <stdio.h>
#include <string.h>
char start[11], target[11], a[5001][11], adj[5001][5001];
int dist[5001][11], queue[55011];
long long ways[5001][11];
int main()
{
    int n, i, j, p;
    int front = 0, rear = 0;
    int targetI = -1;
    int L;
    scanf("%s %s", start, target);
    scanf("%d", &n);
    L = strlen(start);
    for(i = 0; i < n; i++)
    {
        scanf("%s", a[i]);
        if(strcmp(a[i], target) == 0)
            targetI = i;
    }
    if(targetI == -1)
    {
        printf("-1 0");
        return 0;
    }
    strcpy(a[n], start);
    for(i = 0; i <= n; i++)
    {
        for(j = i + 1; j <= n; j++)
        {
            int count = 0, pos = -1;
            for(p = 0; p < L; p++)
            {
                if(a[i][p] != a[j][p])
                {
                    count++;
                    pos = p;
                }
                if(count > 1)
                    break;
            }
            if(count == 1)
            {
                adj[i][j] = pos + 1;
                adj[j][i] = pos + 1;
            }
        }
    }
    queue[rear++] = n * 11 + 10;
    ways[n][10] = 1;
    while(front < rear)
    {
        int state = queue[front++];
        int word = state / 11;
        int last = state % 11;
        for(i = 0; i < n; i++)
        {
            if(adj[word][i] == 0)
                continue;
            p = adj[word][i] - 1;
            if(p == last)
                continue;
            if(dist[i][p] == 0)
            {
                dist[i][p] = dist[word][last] + 1;
                ways[i][p] = ways[word][last];
                queue[rear++] = i * 11 + p;
            }
            else if(dist[i][p] == dist[word][last] + 1)
            {
                ways[i][p] += ways[word][last];
                ways[i][p] %= 1000000007;
            }
        }
    }
    int minimum = 999999;
    long long answer = 0;
    for(i = 0; i < L; i++)
    {
        if(dist[targetI][i] != 0)
        {
            if(dist[targetI][i] < minimum)
            {
                minimum = dist[targetI][i];
                answer = ways[targetI][i];
            }
            else if(dist[targetI][i] == minimum)
            {
                answer += ways[targetI][i];
                answer %= 1000000007;
            }
        }
    }
    if(minimum == 999999)
        printf("-1 0");
    else
        printf("%d %lld", minimum, answer);
    return 0;
}