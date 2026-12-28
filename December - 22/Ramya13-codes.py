m, n = map(int, input().split())
a = list(map(int, input().split())) if m > 0 else []
b = list(map(int, input().split())) if n > 0 else []

if len(a) > len(b):
    a, b = b, a

m, n = len(a), len(b)

low = 0
high = m

while low <= high:
    i = (low + high) // 2
    j = (m + n + 1) // 2 - i

    left1 = float('-inf') if i == 0 else a[i - 1]
    right1 = float('inf') if i == m else a[i]

    left2 = float('-inf') if j == 0 else b[j - 1]
    right2 = float('inf') if j == n else b[j]

    if left1 <= right2 and left2 <= right1:

        if (m + n) % 2 == 1:
            median = max(left1, left2)
        else:
            median = (max(left1, left2) +
                      min(right1, right2)) / 2

        print(f"{median:.5f}")
        break

    elif left1 > right2:
        high = i - 1

    else:
        low = i + 1