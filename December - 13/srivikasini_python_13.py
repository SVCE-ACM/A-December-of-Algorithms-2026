n = int(input())
a = sorted(map(int, input().split()))
ans = 0

for i in range(n - 2):
    if i > 0 and a[i] == a[i - 1]:
        continue
    l, r = i + 1, n - 1
    while l < r:
        s = a[i] + a[l] + a[r]
        if s < 0:
            l += 1
        elif s > 0:
            r -= 1
        else:
            ans += 1
            l += 1
            r -= 1
            while l < r and a[l] == a[l - 1]:
                l += 1
            while l < r and a[r] == a[r + 1]:
                r -= 1

print(ans)

