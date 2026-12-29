#include <stdio.h>
#include<string.h>
void main() {
    char a[20][20],t[20];
    int i,j,n;
    scanf("%d",&n);
    for(i=0;i<n;i++)
        {
            scanf("%s",&a[i]);
        }
    for(i=0;i<n-1;i++)
        {
            for(j=0;j<n-1;j++)
                {
                    if(strlen(a[j])>strlen(a[j+1]))
                    {
                        strcpy(t,a[j]);
                        strcpy(a[j],a[j+1]);
                        strcpy(a[j+1],t);
                    }
                }
        }
     for(i=0;i<n;i++)
        {
            printf("%s ",a[i]);
        }
}