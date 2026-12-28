n = int(input())
words = input().split()

groups = {}

for word in words:
    key = ''.join(sorted(word))

    if key in groups:
        groups[key] += 1
    else:
        groups[key] = 1

print(len(groups), max(groups.values()))