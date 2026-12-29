#include<stdio.h>
void main()
{
    int m,n,k;
    int i,o=0,t=0;
    scanf("%d%d%d",&m,&n,&k);
    int a[m],b[n],c[m+n];
    for(i=0;i<m;i++)
        {
            scanf("%d",&a[i]);
        }
    for(i=0;i<n;i++)
        {
            scanf("%d",&b[i]);
        }
    i=0;
    while(i<(m+n))
        {
            if(a[o]<b[t] && o<m)
            {
                c[i]=a[o];
                o++;
            }
            else
            {
                c[i]=b[t];
                t++;
            }
            i++;
        }
    printf("%d",c[k-1]);
}
