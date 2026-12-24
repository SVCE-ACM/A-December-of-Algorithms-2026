#include <stdio.h>
int main()
{
    int n,m,i,id,order[100],friend[101]={0};
    scanf("%d %d",&n,&m);
    for(i=0;i<n;i++)
        scanf("%d",&order[i]);
    for(i=0;i<m;i++)
    {
        scanf("%d",&id);
        friend[id]=1;
    }
    for(i=0;i<n;i++)
        if(friend[order[i]])
            printf("%d ",order[i]);
    printf("\n");
    return 0;
}