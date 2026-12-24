#include <stdio.h>
int h[200000], w[200000];
int left[200000], right[200000];
int stack[200000];
long long sum[200001];
int main()
{
    int n, p, i, top = -1;
    long long area, max = 0;
    scanf("%d %d", &n, &p);
    for(i = 0; i < n; i++)
        scanf("%d", &h[i]);
    for(i = 0; i < n; i++)
        scanf("%d", &w[i]);
    sum[0] = 0;
    for(i = 0; i < n; i++)
        sum[i + 1] = sum[i] + w[i];
    for(i = 0; i < n; i++)
    {
        while(top != -1 && h[stack[top]] >= h[i])
            top--;
        if(top == -1)
            left[i] = -1;
        else
            left[i] = stack[top];
        stack[++top] = i;
    }
    top = -1;
    for(i = n - 1; i >= 0; i--)
    {
        while(top != -1 && h[stack[top]] >= h[i])
            top--;
        if(top == -1)
            right[i] = n;
        else
            right[i] = stack[top];
        stack[++top] = i;
    }
    for(i = 0; i < n; i++)
    {
        if(left[i] < p && right[i] > p)
        {
            long long width =
                sum[right[i]] - sum[left[i] + 1];
            area = (long long)h[i] * width;
            if(area > max)
                max = area;
        }
    }
    printf("%lld", max);
    return 0;
}