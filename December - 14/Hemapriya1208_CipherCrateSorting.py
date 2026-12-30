n = int(input())
words = input().split()

groups = {}

for word in words:
    key = ''.join(sorted(word))

    if key not in groups:
        groups[key] = 0

    groups[key] += 1

print(len(groups), max(groups.values()))