n = int(input())
A = list(map(str, input().split()))

for i in range(n):
    for j in range(i , n):
        if j<n-1 and len(A[j]) > len(A[j+1]):
            A[j], A[j+1] = A[j+1], A[j]

for i in range(n):
    print(A[i], end = " ")
        