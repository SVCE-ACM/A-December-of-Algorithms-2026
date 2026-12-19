n=int(input())
l1=[]
l2=[]
for i in range(n):
    l1.append(int(input("enter elements:")))
t=int(input("enter target:"))
for i in range(len(l1)):
    sum=0
    c=0
    for j in range(i,len(l1)):
        sum+=l1[j]
        c+=1
        if sum>t:
            l2.append(c)
            break

if l2==[]:
    print("0")
else:
    print(min(l2))

        
