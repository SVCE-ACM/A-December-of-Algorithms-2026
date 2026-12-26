password=input()
s=""
for i in password:
    if i.isalnum():
        s+=i.lower()


if s==s[::-1]:
    print("true") 
else:
    print("false")

