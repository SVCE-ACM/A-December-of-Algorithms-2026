N, T, D = map(int,input().split())
A = list(map(int,input().split()))

small_i = -1
small_j = -1

for i in range(N):
    for j in range(i+1, N):
        if A[i] + A[j] == T and j-i >= D:
            if small_j == -1 or j < small_j:
                small_i = i
                small_j = j
            elif j == small_j and i < small_i:
                small_i = i

print(small_i, small_j)
