n, m = map(int, input().split())

order = list(map(int, input().split()))
friends = list(map(int, input().split()))

friend_set = set(friends)

result = []

for i in order:
    if i in friend_set:
        result.append(i)

print(*result)