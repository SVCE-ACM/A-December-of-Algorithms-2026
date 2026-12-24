#include <stdio.h>
#include <string.h>
char s[200001];
int main()
{
    int l=0,r;
    scanf(" %200000[^\n]",s);
    r=(int)strlen(s)-1;
    while(r>=0 && (s[r]=='\n'||s[r]=='\r'))
        r--;
    while(l<r)
    {
        while(l<r && !((s[l]>='A'&&s[l]<='Z')||(s[l]>='a'&&s[l]<='z')||(s[l]>='0'&&s[l]<='9')))
            l++;
        while(l<r && !((s[r]>='A'&&s[r]<='Z')||(s[r]>='a'&&s[r]<='z')||(s[r]>='0'&&s[r]<='9')))
            r--;
        char a=s[l],b=s[r];
        if(a>='A'&&a<='Z')
            a+=32;
        if(b>='A'&&b<='Z')
            b+=32;
        if(a!=b)
        {
            printf("false\n");
            return 0;
        }
        l++;
        r--;
    }
    printf("true\n");
    return 0;
}