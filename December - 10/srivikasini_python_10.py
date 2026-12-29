
n, m = map(int, input().split())
order = list(map(int, input().split()))
friends = set(map(int, input().split()))

result = []

for participant in order:
    if participant in friends:
        result.append(participant)

print(*result)
