from collections import defaultdict, deque

print("ALTERNATING-SENSOR TRANSFORMATIONS")

MOD = 1000000007

start, target = input("Enter the starting word and target word: ").split()

n = int(input("Enter the number of dictionary words: "))

words = []

print("Enter the dictionary words:")

for _ in range(n):
    words.append(input().strip())

word_set = set(words)

if target not in word_set:
    print("-1 0")

else:
    word_set.add(start)

    # Build wildcard pattern groups
    patterns = defaultdict(list)

    for word in word_set:
        for i in range(len(word)):
            pattern = word[:i] + "*" + word[i + 1:]
            patterns[pattern].append(word)

    # State: (current word, previous changed position)
    queue = deque()
    queue.append((start, -1))

    distance = {(start, -1): 0}
    ways = {(start, -1): 1}

    shortest = float('inf')
    answer = 0

    while queue:

        word, previous_position = queue.popleft()
        state = (word, previous_position)

        current_distance = distance[state]

        if current_distance >= shortest:
            continue

        if word == target:
            shortest = current_distance
            answer = (answer + ways[state]) % MOD
            continue

        for i in range(len(word)):

            if i == previous_position:
                continue

            pattern = word[:i] + "*" + word[i + 1:]

            for neighbour in patterns[pattern]:

                if neighbour == word:
                    continue

                next_state = (neighbour, i)
                new_distance = current_distance + 1

                if next_state not in distance:

                    distance[next_state] = new_distance
                    ways[next_state] = ways[state]

                    queue.append(next_state)

                elif distance[next_state] == new_distance:

                    ways[next_state] = (
                        ways[next_state] + ways[state]
                    ) % MOD

    if shortest == float('inf'):
        print("-1 0")
    else:
        print(shortest, answer)