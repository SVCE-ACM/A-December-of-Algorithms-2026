print("CARGO BALANCE TRIPLES")

n = int(input("Enter the number of crates: "))
arr = list(map(int, input("Enter the crate weight offsets: ").split()))

arr.sort()

triples = set()

for i in range(n - 2):
    left = i + 1
    right = n - 1

    while left < right:
        total = arr[i] + arr[left] + arr[right]

        if total == 0:
            triples.add((arr[i], arr[left], arr[right]))
            left += 1
            right -= 1

        elif total < 0:
            left += 1

        else:
            right -= 1

print("Number of distinct balanced triples:", len(triples))