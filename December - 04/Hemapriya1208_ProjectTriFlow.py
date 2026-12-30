n = int(input())
a = list(map(int, input().split()))

i = 0

while i < n - 1 and a[i] < a[i + 1]:
    i += 1
p = i

while i < n - 1 and a[i] > a[i + 1]:
    i += 1
q = i

while i < n - 1 and a[i] < a[i + 1]:
    i += 1

if p > 0 and q > p and i > q and i == n - 1:
    print("true")
else:
    print("false")
