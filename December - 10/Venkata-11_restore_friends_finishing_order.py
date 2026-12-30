n,m = map(int,input().split())
P = list(map(int,input().split()))
F = list(map(int,input().split()))

for i in range(n):
    if P[i] in F:
        print(P[i], end=' ')