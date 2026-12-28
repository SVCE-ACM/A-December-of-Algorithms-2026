n, p = map(int, input().split())
h = list(map(int, input().split()))
w = list(map(int, input().split()))
left = right = p

min_height = h[p]
total_width = w[p]

ans = min_height * total_width

while left > 0 or right < n - 1:

    if left == 0:
        right += 1
        min_height = min(min_height, h[right])
        total_width += w[right]

    elif right == n - 1:
        left -= 1
        min_height = min(min_height, h[left])
        total_width += w[left]

    elif h[left - 1] > h[right + 1]:
        left -= 1
        min_height = min(min_height, h[left])
        total_width += w[left]

    else:
        right += 1
        min_height = min(min_height, h[right])
        total_width += w[right]

    ans = max(ans, min_height * total_width)

print(ans)