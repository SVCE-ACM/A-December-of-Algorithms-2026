#include <stdio.h>
int main()
{ 
    int a[100000],n,i,left=0,best; 
    long long x,sum=0; 
    scanf("%d %lld",&n,&x); 
    for(i=0;i<n;i++)
       scanf("%d",&a[i]); 
    best=n+1; 
    for(i=0;i<n;i++)
    {
        sum+=a[i];
        while(sum>x)
        {
            int len=i-left+1;
                if(len<best)
                   best=len;
            sum-=a[left++];
        }
    } 
    printf("%d\n",best==n+1 ? 0:best);
    return 0;
}
