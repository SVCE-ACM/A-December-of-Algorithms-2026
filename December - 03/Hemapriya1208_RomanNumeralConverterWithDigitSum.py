s = input().strip()

values = {
    'I': 1, 'V': 5, 'X': 10,
    'L': 50, 'C': 100, 'D': 500, 'M': 1000
}

num = 0

for i in range(len(s)):
    if i + 1 < len(s) and values[s[i]] < values[s[i + 1]]:
        num -= values[s[i]]
    else:
        num += values[s[i]]

digit_sum = sum(int(digit) for digit in str(num))

print(num, digit_sum)
