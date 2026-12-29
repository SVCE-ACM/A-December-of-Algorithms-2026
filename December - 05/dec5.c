#include <stdio.h>
void main() {
    int i,j,n,t,d,t1=-1,t2=-1;
    scanf("%d%d%d",&n,&t,&d);
    int a[n];
    for(i=0;i<n;i++)
        {
            scanf("%d", &a[i]);
        }
    for(i=0;i<n;i++)
        {
            for(j=i;j<n;j++)
                {
                    if((i+d)>=j)
                        continue;
                    if((a[i]+a[j])==t)
                    {
                        t1=i;
                        t2=j;
                        goto end;
                    }
                }
        }
    end:
    printf("%d  %d\n",t1,t2);
}
