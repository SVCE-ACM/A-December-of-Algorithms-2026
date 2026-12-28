password = input()

s = ""

for ch in password:
    if ch.isalnum():
        s += ch.lower()

if s == s[::-1]:
    print("true")
else:
    print("false")