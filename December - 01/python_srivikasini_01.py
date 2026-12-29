n=int(input())
points=list(map(int,input().split()))
target=int(input())
count=0
for i in range (len(points)):
  for j in range(i+2,len(points)):
    if points[i]+points[j]==target:
      count+=1
print(count)
