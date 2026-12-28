n = int(input())
a = list(map(int, input().split()))
a.sort()
count = 0
for i in range(n - 2):

    if i > 0 and a[i] == a[i - 1]:
        continue

    left = i + 1
    right = n - 1

    while left < right:

        s = a[i] + a[left] + a[right]

        if s == 0:
            count += 1

            x = a[left]
            y = a[right]

            while left < right and a[left] == x:
                left += 1

            while left < right and a[right] == y:
                right -= 1

        elif s < 0:
            left += 1

        else:
            right -= 1

print(count)