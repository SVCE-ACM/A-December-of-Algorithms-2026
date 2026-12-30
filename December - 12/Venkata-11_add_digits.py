num = int(input())

while num > 9:
    sum = 0
    digit  = num

    while digit > 0:
        rem = digit % 10
        sum = sum + rem
        digit = digit // 10
    num = sum
print(num)