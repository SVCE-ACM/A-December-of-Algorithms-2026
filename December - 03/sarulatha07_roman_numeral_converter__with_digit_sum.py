
s = input()

roman = {
    'I': 1,
    'V': 5,
    'X': 10,
    'L': 50,
    'C': 100,
    'D': 500,
    'M': 1000
}

num = 0

for i in range(len(s)):
    if i + 1 < len(s) and roman[s[i]] < roman[s[i + 1]]:
        num -= roman[s[i]]
    else:
        num += roman[s[i]]

digit_sum = 0
temp = num

while temp > 0:
    digit_sum += temp % 10
    temp //= 10

print(num, digit_sum)
