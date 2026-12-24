#include <stdio.h>
int start[100005], adj[200005], link[200005];
int deg[100005], ans[100005];
int h[100005], size = 0;
void insert(int x)
{
    int i;
    size++;
    i = size;
    while(i > 1 && h[i/2] > x)
    {
        h[i] = h[i/2];
        i = i/2;
    }
    h[i] = x;
}
int removemin()
{
    int min = h[1];
    int x = h[size--];
    int i = 1, c;
    while(2*i <= size)
    {
        c = 2*i;
        if(c < size && h[c+1] < h[c])
            c++;
        if(x <= h[c])
            break;
        h[i] = h[c];
        i = c;
    }
    h[i] = x;
    return min;
}
int main()
{
    int n, m, i, a, b, u;
    int count = 0;
    scanf("%d %d", &n, &m);
    for(i = 0; i < n; i++)
        start[i] = -1;
    for(i = 0; i < m; i++)
    {
        scanf("%d %d", &a, &b);
        adj[i] = b;
        link[i] = start[a];
        start[a] = i;
        deg[b]++;
    }
    for(i = 0; i < n; i++)
    {
        if(deg[i] == 0)
            insert(i);
    }
    while(size > 0)
    {
        u = removemin();
        ans[count++] = u;
        for(i = start[u]; i != -1; i = link[i])
        {
            b = adj[i];
            deg[b]--;
            if(deg[b] == 0)
                insert(b);
        }
    }
    if(count != n)
    {
        printf("-1");
        return 0;
    }
    for(i = 0; i < n; i++)
    {
        if(i > 0)
            printf(" ");
        printf("%d", ans[i]);
    }
    return 0;
}