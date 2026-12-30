z=list(map(int,input().split()))
a=list(map(int,input().split()))
b=list(map(int,input().split()))
c=[]
n=z[0]
m=z[1]
k=z[2]
i=0
j=0

while i<n and j<m:
    if a[i] < b[j]:
        c.append(a[i])
        i=i+1
    else:
        c.append(b[j])
        j=j+1

print(c[k-1])