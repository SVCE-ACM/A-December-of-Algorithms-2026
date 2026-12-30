password = input().lower()
reverse_password = password[::-1]

if password == reverse_password:
    print("true")
else:
    print("false")