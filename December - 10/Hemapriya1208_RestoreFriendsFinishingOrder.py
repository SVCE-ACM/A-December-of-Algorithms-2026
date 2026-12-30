n, m = map(int, input().split())
order = list(map(int, input().split()))
friends = set(map(int, input().split()))

result = []

for i in order:
    if i in friends:
        result.append(i)

print(*result)
     