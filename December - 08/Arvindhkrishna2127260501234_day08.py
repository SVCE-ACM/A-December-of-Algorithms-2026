l2=[]
n = int(input())
l1 = list(map(int, input().split()))
for i in range(len(l1)):
    sum=0
    for j in range(i+1):
        sum=sum+l1[j]
    l2.append(sum)
print(l2)
