n= int(input("Number of elements: "))
a= list(map(int,input().split()))
target=int(input())

if len(a)!=n:
    print("Invalid input")

count=0
for i in range(n):
    for j in range(i+2,n):
        if a[i]+a[j]==target:
            count=count+1
print(count)