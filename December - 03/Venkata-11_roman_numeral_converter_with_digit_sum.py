Roman={
    "I": 1,
    "V": 5,
    "X": 10,
    "L": 50,
    "C": 100,
    "D": 500,
    "M": 1000
}

Num = input("Enter a Roman numeral: ")
value=0
for i in range(len(Num)):
    if i<len(Num)-1 and Roman[Num[i]] < Roman[Num[i+1]]:
        value = value - Roman[Num[i]]
    else:
        value = value +Roman[Num[i]]
print(value,end=" ")

digit_sum=0
while value>0:
    rem = value % 10
    digit_sum = digit_sum + rem
    value = value // 10
print(digit_sum)