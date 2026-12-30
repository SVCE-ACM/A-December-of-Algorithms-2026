n  = int(input())
l = list(map(int,input().split()))
i = 0

while i<n-1 and l[i] < l[i+1]:
    i = i + 1
if i==0:
    print("false")
    exit()

middle = i
while i<n-1 and l[i] > l[i+1]:
    i = i + 1
if i==middle:
    print("false")
    exit()

last = i
while i<n-1 and l[i] < l[i+1]:
    i = i + 1   
if i==last:
    print("false")
    exit()

if i==n-1:
    print("true")   
else:
    print("false")
