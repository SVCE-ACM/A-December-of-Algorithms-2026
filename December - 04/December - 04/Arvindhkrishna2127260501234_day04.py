l=[]
for i in range(int(input("enter number of elememnts:"))):
    l.append(int(input("enter elements:")))
p=1
for i in range(1,len(l)):
    if l[i]<l[i-1]:
        if p==1:
            p=2
        elif p==3:
            p=4
    elif l[i]>l[i-1]:
        if p==2:
            p=3
        elif p==3:
            p=3
    else:
        p=4
if p==3 and l[0]<l[1]:
    print(True)
else:
    print(False)
    
