#include<stdio.h>
void main()
{
    int m,n;
    int i,o=0,t=0,d=0;
    scanf("%d%d",&m,&n);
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
    while(i<(m+n-d))
        {
            
            if(o<m&&(a[o]<b[t]|| t>=n))
            {
                if(a[o]<0){
                    o++;
                    d++;
                    continue;
                }
                c[i]=a[o];
                o++;
            }
            else
            {
                if(b[t]<0){
                    t++;
                    d++;
                    continue;
                }
                c[i]=b[t];
                t++;
            }
            i++;
        }
    if((m+n-d)==0){
        printf("[]");
    }
    else {
        for(i=0;i<(m+n-d);i++)
        {
            printf("%d ",c[i]);
        }
    }
}