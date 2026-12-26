
from collections import deque

start, target = input().split()
N = int(input())

words = set()

for i in range(N):
    words.add(input().strip())

if target not in words:
    print(-1, 0)
else:
    mod = 1000000007
    L = len(start)

    queue = deque()
    queue.append((start, -1))

    dist = {(start, -1): 0}
    ways = {(start, -1): 1}

    while queue:
        word, last = queue.popleft()
        state = (word, last)

        for i in range(L):
            if i == last:
                continue

            for ch in "abcdefghijklmnopqrstuvwxyz":
                if ch == word[i]:
                    continue

                newword = word[:i] + ch + word[i+1:]

                if newword not in words:
                    continue

                newstate = (newword, i)
                newdist = dist[state] + 1

                if newstate not in dist:
                    dist[newstate] = newdist
                    ways[newstate] = ways[state]
                    queue.append(newstate)

                elif dist[newstate] == newdist:
                    ways[newstate] = (ways[newstate] + ways[state]) % mod

    ans = float('inf')
    count = 0

    for state in dist:
        if state[0] == target:
            if dist[state] < ans:
                ans = dist[state]
                count = ways[state]

            elif dist[state] == ans:
                count = (count + ways[state]) % mod

    if ans == float('inf'):
        print(-1, 0)
    else:
        print(ans, count)
