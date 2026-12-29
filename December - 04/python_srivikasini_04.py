n = int(input())
nums = list(map(int, input().split()))
i = 0

while i + 1 < n and nums[i] < nums[i + 1]:
    i += 1

if i == 0:
    print("false")
else:
    peak = i

    while i + 1 < n and nums[i] > nums[i + 1]:
        i += 1

    if i == peak:
        print("false")
    else:
        valley = i

        while i + 1 < n and nums[i] < nums[i + 1]:
            i += 1

        if i == valley:
            print("false")
        else:
            print(i == n - 1)
