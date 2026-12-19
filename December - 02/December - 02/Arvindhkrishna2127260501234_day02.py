l1=[]
l2=[]
l3=[]
n=int(input("Enter the number of elements in the first list: "))
m=int(input("Enter the number of elements in the second list: "))
t=int(input("enter target:"))
for i in range(n):
    l1.append(int(input("Enter the elements of the first list: ")))
for j in range(m):
    l2.append(int(input("Enter the elements of the second list: ")))    
l3=l1+l2
l3.sort()
print(l3[t-1])
