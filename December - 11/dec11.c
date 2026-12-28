#include<stdio.h>
#include<stdio.h>
#include<string.h>
void main()
{
    char a[100],i,t=1;
    scanf("%[^\n]",&a);
    int n=strlen(a);
    for(i=0;i<n;i++)
        {
            if(a[i]>=65 && a[i]<=90)
            {
                a[i]=a[i]+32;
            }
        }
    for(i=0;i<=(n-i-1);i++)
        {
            if(a[i]!=a[n-i-1])
            {
                t=0;
                printf("false\n");
                break;
            }
        }
    if(t)
    {
        printf("true\n");
    }
}