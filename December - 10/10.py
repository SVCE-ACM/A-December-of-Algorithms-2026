print("RESTORE FRIENDS' FINISHING ORDER")

n, m = map(int, input("Enter number of participants and friends: ").split())

order = list(map(int, input("Enter the finishing order: ").split()))
friends = list(map(int, input("Enter your friends' IDs: ").split()))

friend_set = set(friends)

result = []

for participant in order:
    if participant in friend_set:
        result.append(participant)

print(*result)