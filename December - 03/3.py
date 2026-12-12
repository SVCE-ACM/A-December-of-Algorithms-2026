print("ROMAN NUMERAL CONVERTER")

s = input("Enter a valid Roman numeral: ").upper()

values = {
    'I': 1, 'V': 5, 'X': 10,
    'L': 50, 'C': 100,
    'D': 500, 'M': 1000
}

number = 0

for i in range(len(s)):
    if i + 1 < len(s) and values[s[i]] < values[s[i + 1]]:
        number -= values[s[i]]
    else:
        number += values[s[i]]

digit_sum = sum(int(digit) for digit in str(number))

print(number, digit_sum)
