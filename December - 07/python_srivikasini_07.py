text = input()

arr = text.lower().split()

arr.sort(key=lambda x: len(x))

result = " ".join(arr)

print(result.capitalize())
