print("CIPHER CRATE SORTING")

n = int(input("Enter the number of words: "))
words = input("Enter the lowercase words separated by spaces: ").split()

groups = {}

for word in words:
    key = ''.join(sorted(word))

    if key not in groups:
        groups[key] = 0

    groups[key] += 1

number_of_groups = len(groups)

if number_of_groups == 0:
    largest_group = 0
else:
    largest_group = max(groups.values())

print(number_of_groups, largest_group)