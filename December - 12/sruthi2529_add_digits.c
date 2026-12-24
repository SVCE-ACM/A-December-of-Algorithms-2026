#include <stdio.h>
int main()
{ 
    long n; 
    scanf("%ld",&n); 
    while(n>=10)
    {
        long sum=0;
        while(n>0)
        {
            sum+=n%10;
            n/=10;
        }
        n=sum;
    } 
    printf("%ld\n",n);
    return 0;
}
