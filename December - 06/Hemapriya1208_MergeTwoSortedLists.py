n, m = map(int, input().split())

a = list(map(int, input().split())) if n > 0 else []
b = list(map(int, input().split())) if m > 0 else []

c = sorted([x for x in a + b if x >= 0])

if len(c) == 0:
    print("[]")
else:
    print(*c)
