n, p = map(int, input().split())
h = list(map(int, input().split()))
w = list(map(int, input().split()))
left = p
right = p
width = w[p]
height = h[p]
max_area = width * height
while left > 0 or right < n - 1:
    if left == 0:
        right += 1
        height = min(height, h[right])
        width += w[right]
    elif right == n - 1:
        left -= 1
        height = min(height, h[left])
        width += w[left]
    elif h[left - 1] > h[right + 1]:
        left -= 1
        height = min(height, h[left])
        width += w[left]
    else:
        right += 1
        height = min(height, h[right])
        width += w[right]
    area = height * width
    max_area = max(max_area, area)
print(max_area)
