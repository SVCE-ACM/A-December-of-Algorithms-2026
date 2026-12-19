l1=[]
l2=[]
l3=[] 
t=[]  
for i in range(int(input("enter number of elements:"))):
    l1.append(int(input("enter elements for first list:")))
for i in range(int(input("enter number of elements:"))):
    l2.append(int(input("enter elements for second list:")))    
l3=l1+l2
for i in l3:
    if i>=0:
        t.append(i)
t.sort()
print(t)
