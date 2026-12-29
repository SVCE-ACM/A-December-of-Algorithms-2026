s1=input()
s2=input()
target=int(s1.split()[1])
lis=[int(i) for i in s2.split()]
t=0
l=0
r=0
sum=0
min=len(lis)+1
while(r<len(lis)):
    sum+=lis[r]
    while (sum>target):
        if(min>(r-l+1)):
            t=1
            min=r-l+1
        sum-=lis[l]
        l+=1
    r+=1    
if (t):
    print(min) 
else:
    print (t)