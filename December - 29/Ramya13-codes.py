def solve():
    n, k = map(int, input().split())
    a = list(map(int, input().split()))

    vals = sorted(set(a))
    rank = {v: i + 1 for i, v in enumerate(vals)}

    bit = [0] * (len(vals) + 1)

    def update(i, x):
        while i < len(bit):
            bit[i] += x
            i += i & -i

    def kth(kth):
        idx = 0
        step = 1 << (len(bit).bit_length() - 1)

        while step:
            nxt = idx + step
            if nxt < len(bit) and bit[nxt] < kth:
                idx = nxt
                kth -= bit[nxt]
            step >>= 1

        return vals[idx]

    target = (k + 1) // 2

    best = float('-inf')
    ans = 0

    for i in range(n):
        update(rank[a[i]], 1)

        if i >= k:
            update(rank[a[i-k]], -1)

        if i >= k - 1:
            med = kth(target)

            if med > best:
                best = med
                ans = i - k + 1

    print(best, ans)

solve()