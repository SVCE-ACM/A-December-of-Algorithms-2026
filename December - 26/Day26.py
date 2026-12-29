from collections import deque, defaultdict
start, target = input().split()
n = int(input())
words = set(input().strip() for _ in range(n))
MOD = 10**9 + 7
if target not in words:
    print(-1, 0)
else:
    dist = {}
    count = defaultdict(int)
    q = deque([(start, -1)])
    dist[(start, -1)] = 0
    count[(start, -1)] = 1
    while q:
        word, last = q.popleft()
        d = dist[(word, last)]
        for i in range(len(word)):
            if i == last:
                continue
            for ch in 'abcdefghijklmnopqrstuvwxyz':
                if ch == word[i]:
                    continue
                new_word = word[:i] + ch + word[i+1:]
                if new_word not in words:
                    continue
                state = (new_word, i)
                if state not in dist:
                    dist[state] = d + 1
                    count[state] = count[(word, last)]
                    q.append(state)
                elif dist[state] == d + 1:
                    count[state] = (
                        count[state] + count[(word, last)]
                    ) % MOD
    min_dist = min(
        (dist[state] for state in dist if state[0] == target),
        default=float('inf')
    )
    if min_dist == float('inf'):
        print(-1, 0)
    else:
        total = sum(
            count[state]
            for state in dist
            if state[0] == target and dist[state] == min_dist
        ) % MOD
        print(min_dist, total)
