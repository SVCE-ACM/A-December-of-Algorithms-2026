n = int(input())
a = list(map(int, input().split()))

i = 0

while i < n-1 and a[i] < a[i+1]:
    i += 1

if i == 0 or i == n-1:
    print("false")
else:
    j = i

    while i < n-1 and a[i] > a[i+1]:
        i += 1

    if i == j or i == n-1:
        print("false")
    else:
        j = i

        while i < n-1 and a[i] < a[i+1]:
            i += 1

        if i == j or i != n-1:
            print("false")
        else:
            print("true")