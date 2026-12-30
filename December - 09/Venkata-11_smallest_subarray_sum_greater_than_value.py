n,x = map(int,input().split())
a = list(map(int,input().split()))

start = 0
sum = 0
len = n + 1

for i in range(n):
    sum = sum + a[i]
    while sum > x:
        len = min(len,i - start + 1)
        sum = sum - a[start]
        start = start + 1

if len == n + 1:
    print(0)
else:
    print(len)