N,T = map(int,input().split())
arr = list(map(int,input().split()))

cells_min = [float('inf')] * (T+1)
cells_combo = [0]*(T+1)

cells_min[0] = 0
cells_combo[0] = 1

Mod = 10**9 + 7
for i in arr:
    for j in range(i,T+1):
        cells_min[j] = min(cells_min[j] , cells_min[j-i]+1)
        cells_combo[j] = (cells_combo[j] + cells_combo[j-i]) % Mod

if cells_min[T] == float('inf'):
    print("-1 0")

else:
    print(cells_min[T],cells_combo[T])