from collections import deque

MOD = 10**9 + 7

start, target = input().split()
N = int(input())

words = {input().strip() for _ in range(N)}

if target not in words:
    print("-1 0")
else:
    words.add(start)

    L = len(start)
    dist = {}
    ways = {}

    queue = deque()
    queue.append((start, -1))

    dist[(start, -1)] = 0
    ways[(start, -1)] = 1

    answer_dist = float('inf')
    answer_ways = 0

    while queue:
        word, last_pos = queue.popleft()
        state = (word, last_pos)

        d = dist[state]

        if d >= answer_dist:
            continue

        for i in range(L):
            if i == last_pos:
                continue
                new_word = word[:i] + ch + word[i + 1:]

                if new_word not in words:
                    continue

                new_state = (new_word, i)
                new_dist = d + 1

                if new_dist < dist.get(new_state, float('inf')):
                    dist[new_state] = new_dist
                    ways[new_state] = ways[state]
                    queue.append(new_state)

                elif new_dist == dist.get(new_state):
                    ways[new_state] = (ways[new_state] + ways[state]) % MOD

                if new_word == target:
                    if new_dist < answer_dist:
                        answer_dist = new_dist
                        answer_ways = ways[new_state]
                    elif new_dist == answer_dist:
                        answer_ways = (answer_ways + ways[state]) % MOD

    if answer_dist == float('inf'):
        print("-1 0")
    else:
        print(answer_dist, answer_ways)    