n=int(input("Enter the number of snack packs:"))
points=list(map(int,input().split()))
target=int(input("Enter the target:"))
count=0
for i in range(n):
    for j in range(i+2,n):
        if points[i]+points[j]==target:
            count+=1

print(count)            