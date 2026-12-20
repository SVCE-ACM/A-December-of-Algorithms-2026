n=int(input())
arr=[]

for i in range(n):
    l,r=map(int,input().split())
    arr.append([l,r])

arr.sort()

merged=[]

for interval in arr:
    if not merged or interval[0]>merged[-1][1]:
        merged.append(interval)
    else:
        merged[-1][1]=max(merged[-1][1],interval[1])

total=0

for l,r in merged:
    total+=r-l+1

print(len(merged),total)    















# n = int(input())

# arr = []

# for i in range(n):
#     l, r = map(int, input().split())
#     arr.append([l, r])

# arr.sort()

# merged = []

# for interval in arr:
#     if not merged or interval[0] > merged[-1][1]:
#         merged.append(interval)
#     else:
#         merged[-1][1] = max(merged[-1][1], interval[1])

# total = 0

# for l, r in merged:
#     total += r - l + 1

# print(len(merged), total)
