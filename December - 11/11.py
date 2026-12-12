print("VALID PALINDROME")

password = input("Enter the password: ")

filtered = ""

for ch in password:
    if ch.isalnum():
        filtered += ch.lower()

if filtered == filtered[::-1]:
    print("true")
else:
    print("false")
    