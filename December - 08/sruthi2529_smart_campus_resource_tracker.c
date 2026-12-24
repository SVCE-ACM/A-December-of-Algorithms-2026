#include <stdio.h>
int main()
{ 
    int n,i; 
    long long sum=0,x; 
    scanf("%d",&n); 
    for(i=0;i<n;i++)
    {
        scanf("%lld",&x);
        sum+=x;
        printf("%lld%s",sum,i==n-1?"\n":" ");
    } 
    return 0; 
}
