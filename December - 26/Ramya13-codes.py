from collections import deque, defaultdict
MOD = 10**9 + 7
start, target = input().split()
n = int(input())
words = {input().strip() for _ in range(n)}

if target not in words:
    print(-1, 0)
    exit()

words.add(start)

L = len(start)

dist = {}
ways = defaultdict(int)
q = deque()

# State: (current word, previous changed position)
for i in range(L):
    dist[(start, i)] = 0
    ways[(start, i)] = 0

dist[(start, -1)] = 0
ways[(start, -1)] = 1
q.append((start, -1))

while q:
    word, prev = q.popleft()
    d = dist[(word, prev)]

    for i in range(L):

        if i == prev:
            continue

        for ch in "abcdefghijklmnopqrstuvwxyz":

            if ch == word[i]:
                continue

            new_word = word[:i] + ch + word[i+1:]

            if new_word not in words:
                continue

            state = (new_word, i)

            if state not in dist:
                dist[state] = d + 1
                ways[state] = ways[(word, prev)]
                q.append(state)

            elif dist[state] == d + 1:
                ways[state] = (ways[state] + ways[(word, prev)]) % MOD

# Find shortest distance and total ways
ans_dist = float('inf')
ans_ways = 0

for i in range(L):
    state = (target, i)

    if state in dist:
        if dist[state] < ans_dist:
            ans_dist = dist[state]
            ans_ways = ways[state]

        elif dist[state] == ans_dist:
            ans_ways = (ans_ways + ways[state]) % MOD

if ans_dist == float('inf'):
    print(-1, 0)
else:
    print(ans_dist, ans_ways % MOD)