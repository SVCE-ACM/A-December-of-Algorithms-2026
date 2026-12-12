print("SORT STRINGS BY LENGTH")

n = int(input("Enter the number of strings: "))
arr = input("Enter the strings separated by spaces: ").split()

# Python sorting is stable.
arr.sort(key=len)

print(*arr)
