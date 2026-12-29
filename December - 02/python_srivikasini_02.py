n, m, k = map(int, input().split())

a = list(map(int, input().split()))

b = list(map(int, input().split()))

sort = sorted(a + b)

ans = sort[k-1]

print(ans)
