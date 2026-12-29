#include<stdio.h>
void main()
{
    int i,c=0;
    char a[100];
    scanf(" %s",&a);
    for(i=0;a[i]!='\0';i++)
        {
            switch(a[i])
                {
                    case 'I':
                    if(a[i+1]=='V')
                    {
                        c+=4;
                        i++;
                    }
                    else if (a[i+1]=='X')
                    {
                        c+=9;
                        i++;
                    }
                    else
                    {
                        c+=1;
                    }
                    break;
                    case 'V':
                    c+=5;
                    break;
                    case 'X':
                    if(a[i+1]=='L')
                    {
                        c+=40;
                        i++;
                    }
                    else if (a[i+1]=='C')
                    {
                        c+=90;
                        i++;
                    }
                    else
                    {
                        c+=10;
                    }
                    break;
                    case 'L':
                    c+=50;
                    break;
                    case 'C':
                    if(a[i+1]=='D')
                    {
                        c+=400;
                        i++;
                    }
                    else if (a[i+1]=='M')
                    {
                        c+=900;
                        i++;
                    }
                    else
                    {
                        c+=100;
                    }
                    break;
                    case 'D':
                    c+=500;
                    break;
                    case'M':
                    c+=1000;
                    break;
                }
        }
    printf("%d\n", c);
}
