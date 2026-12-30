N = int(input())
offset = list(map(int, input().split()))
count = 0
offset.sort()

if len(offset) != N:
    print("Invalid input")
    exit()

for i in range(N - 2):
    if i > 0 and offset[i] == offset[i - 1]:
        continue

    left = i + 1
    right = N - 1

    while left < right:
        sum = offset[i] + offset[left] + offset[right]
        if sum == 0:
            count += 1
            left += 1
            right -= 1

            while left < right and offset[left] == offset[left - 1]:
                left += 1  

            while left < right and offset[right] == offset[right + 1]:
                right -= 1
        elif sum < 0:
            left += 1   
        else:
            right -= 1 
print(count)