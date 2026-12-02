#include <stdio.h>
int main() {
    int c=0,arr[100],n,target;
    printf("Enter the number of elements in the array: ");
    scanf("%d",&n);
    printf("Enter the elements of the array:");
    for (int i=0;i<n;i++)
    {
        scanf("%d",&arr[i]);
    }
    printf("Enter the target element:");
    scanf("%d",&target);
    for (int i=0;i<n;i++)
    {
        for (int j=i+2;j<n;j++)
        {
            if ((arr[i]+arr[j])==target)
            {
                c++;
            }
        }
    }
    printf("The number of pairs whose sum is equal to the target element is:%d\n",c);
    return 0;
}
