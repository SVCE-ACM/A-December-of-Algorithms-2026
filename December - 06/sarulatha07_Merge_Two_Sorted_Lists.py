
n, m = map(int, input().split())

a = list(map(int, input().split())) if n > 0 else []
b = list(map(int, input().split())) if m > 0 else []

c = [x for x in a + b if x >= 0]

c.sort()

if c:
    print(*c)
else:
    print("[]")
