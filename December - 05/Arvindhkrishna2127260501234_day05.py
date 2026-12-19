n=int(input("enter number of elements:"))
l=[]
f=0
for i in range(n):
    l.append(int(input("enter elements:")))
t=int(input("enter targert:"))
d=int(input("enter distance:"))
for j in range(n):
    for i in range(j):
        if l[i]+l[j]==t and abs(j-i)>=d:
            print(j,i)
            f=1
            break
if f==0:
    print("-1,-1")
