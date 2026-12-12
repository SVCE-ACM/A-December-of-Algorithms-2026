print("K-TH ELEMENT OF TWO SORTED ARRAYS")

n, m, k = map(int, input("Enter n, m and k: ").split())

a = list(map(int, input("Enter the first sorted array: ").split()))
b = list(map(int, input("Enter the second sorted array: ").split()))

i = 0
j = 0
merged = []

while i < n and j < m:
    if a[i] <= b[j]:
        merged.append(a[i])
        i += 1
    else:
        merged.append(b[j])
        j += 1

merged.extend(a[i:])
merged.extend(b[j:])

print("K-th smallest element:", merged[k - 1])
