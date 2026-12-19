l1=[]
l2=[]
l3=[]
for i in range(int(input("enter number of elements:"))):        
    l1.append(int(input("enter elements for first list:"))) 
for i in range(int(input("enter number of elements:"))):
    l2.append(int(input("enter elements for second list:")))
for i in range(len(l1)):
    for j in range(len(l2)):
        if l1[i]==l2[j]:
            l3.append(l1[i])
            break
print(l3)
