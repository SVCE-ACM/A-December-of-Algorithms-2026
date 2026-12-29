#include<stdio.h>
void main()
{
    int max,min,i,numsSize,t=0,c=0;
    scanf("%d",&numsSize);
    for(i=1;i<numsSize;i++)
        {
            scanf("%d",&nums[i]);
        }
    int nums[numsSize];
    max=nums[0];
        for(i=0;i<numsSize;i++)
        {
            if((i+1)<numsSize)
            {
                if(nums[i]==nums[i+1])
                {
                    c=0;
                    break;
                }
            }
            if(c==0)
            {
                max=(max<nums[i])?nums[i]:max;
                if(max>nums[i])
                {
                    if(i==(t+1))
                        break;
                    c++;
                    t=i;
                    min=nums[i];
                }
            }
            if(c==1)
            {
                min=(min>nums[i])?nums[i]:min;
                if(min<nums[i])
                {
                    c++;
                    t=i;
                    max=nums[i];
                }
                 

            }
            if(c==2)
            {
                max=(max<nums[i])?nums[i]:max;
                if(max>nums[i])
                {
                    c++;
                }
                
            }
        }
    if(c==2)
    printf("true");
    else
    printf("false");
}
