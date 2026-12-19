n = int(input())
w = str(n)

while len(w) > 1:
    sum = 0
    for i in range(len(w)):
        sum += int(w[i])
    w = str(sum)

print(w)
