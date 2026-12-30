password = input()

s = ''.join(ch.lower() for ch in password if ch.isalnum())

if s == s[::-1]:
    print("true")
else:
    print("false")
     
