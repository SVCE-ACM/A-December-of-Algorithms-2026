
N, P = map(int, input().split())

h = list(map(int, input().split()))
w = list(map(int, input().split()))

max_area = 0

for i in range(P, -1, -1):
    min_height = float('inf')
    total_width = 0

    for j in range(i, N):
        min_height = min(min_height, h[j])
        total_width += w[j]

        if j >= P:
            area = min_height * total_width
            max_area = max(max_area, area)

print(max_area)
