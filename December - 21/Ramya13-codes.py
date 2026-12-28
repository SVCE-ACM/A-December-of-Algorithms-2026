n, k = map(int, input().split())
arr = list(map(int, input().split()))

freq = {0: 1}
prefix = 0
count = 0

for x in arr:
    prefix += x

    if prefix - k in freq:
        count += freq[prefix - k]

    freq[prefix] = freq.get(prefix, 0) + 1

print(count)