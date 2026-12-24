#include <stdio.h>
int l[100000], r[100000];
int a[100000], b[100000];
void mergeSort(int low, int high)
{
    int mid, i, j, k, t;
    if(low >= high)
        return;
    mid = (low + high) / 2;
    mergeSort(low, mid);
    mergeSort(mid + 1, high);
    i = low;
    j = mid + 1;
    k = low;
    while(i <= mid && j <= high)
    {
        if(l[i] <= l[j])
        {
            a[k] = l[i];
            b[k] = r[i];
            i++;
        }
        else
        {
            a[k] = l[j];
            b[k] = r[j];
            j++;
        }
        k++;
    }
    while(i <= mid)
    {
        a[k] = l[i];
        b[k] = r[i];
        i++;
        k++;
    }
    while(j <= high)
    {
        a[k] = l[j];
        b[k] = r[j];
        j++;
        k++;
    }
    for(t = low; t <= high; t++)
    {
        l[t] = a[t];
        r[t] = b[t];
    }
}
int main()
{
    int n, i;
    int start, end;
    int count = 0;
    long long hours = 0;
    scanf("%d", &n);
    for(i = 0; i < n; i++)
        scanf("%d %d", &l[i], &r[i]);
    mergeSort(0, n - 1);
    start = l[0];
    end = r[0];
    for(i = 1; i < n; i++)
    {
        if(l[i] <= end)
        {
            if(r[i] > end)
                end = r[i];
        }
        else
        {
            count++;
            hours = hours + (long long)(end - start + 1);
            start = l[i];
            end = r[i];
        }
    }
    count++;
    hours = hours + (long long)(end - start + 1);
    printf("%d %lld", count, hours);
    return 0;
}