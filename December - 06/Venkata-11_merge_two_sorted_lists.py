z=list(map(int,input().split()))
a=list(map(int,input().split()))
b=list(map(int,input().split()))
c=[]
n=z[0]
m=z[1]
i=0
j=0

while i<n and j<m:
    if a[i] < b[j]:    
        if a[i] >=0:    
            c.append(a[i])
            i=i+1
        else:
            i=i+1
    else:
        if b[j] >=0:
            c.append(b[j])
            j=j+1
        else:
            j=j+1

while i<n:
    if a[i] >=0:
        c.append(a[i])
        i=i+1
    else:
        i=i+1

while j<m:
    if b[j] >=0:
        c.append(b[j])
        j=j+1
    else:
        j=j+1

print(c)