n, t, d = map(int, input().split())
a = list(map(int, input().split()))

seen = {}

for j in range(d, n):
    i = j - d

    if a[i] not in seen:
        seen[a[i]] = i

    x = t - a[j]

    if x in seen:
        print(seen[x], j)
        break
else:
    print(-1, -1)
