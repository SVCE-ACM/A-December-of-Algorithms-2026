#include <stdio.h>
int a[100000], left[100000], right[100000], queue[100000];
long long gain[100000];
int main()
{
    int n, i, pos = 1, front = 0, rear = 0;
    long long l, r, total, maxSum = -1000000000000LL;
    scanf("%d", &n);
    for(i = 0; i < n; i++)
    {
        scanf("%d", &a[i]);
        left[i] = -1;
        right[i] = -1;
    }
    if(a[0] != -1)
        queue[rear++] = 0;
    while(front < rear && pos < n)
    {
        int parent = queue[front++];
        if(pos < n)
        {
            if(a[pos] != -1)
            {
                left[parent] = pos;
                queue[rear++] = pos;
            }
            pos++;
        }
        if(pos < n)
        {
            if(a[pos] != -1)
            {
                right[parent] = pos;
                queue[rear++] = pos;
            }
            pos++;
        }
    }
    for(i = rear - 1; i >= 0; i--)
    {
        int node = queue[i];
        l = 0;
        r = 0;
        if(left[node] != -1)
            l = gain[left[node]];
        if(right[node] != -1)
            r = gain[right[node]];
        if(l < 0)
            l = 0;
        if(r < 0)
            r = 0;
        total = a[node] + l + r;
        if(total > maxSum)
            maxSum = total;
        if(l > r)
            gain[node] = a[node] + l;
        else
            gain[node] = a[node] + r;
    }
    printf("%lld", maxSum);
    return 0;
}