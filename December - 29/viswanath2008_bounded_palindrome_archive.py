import sys


MOD = 1_000_000_007


def minimum_partitions(s, limit):
    n = len(s)
    palindrome = [bytearray(n) for _ in range(n)]

    for left in range(n - 1, -1, -1):
        row = palindrome[left]
        for right in range(left, n):
            if s[left] == s[right] and (
                right - left < 2 or palindrome[left + 1][right - 1]
            ):
                row[right] = 1

    best = [n + 1] * (n + 1)
    ways = [0] * (n + 1)
    best[0] = 0
    ways[0] = 1

    for end in range(1, n + 1):
        for start in range(max(0, end - limit), end):
            if palindrome[start][end - 1]:
                candidate = best[start] + 1
                if candidate < best[end]:
                    best[end] = candidate
                    ways[end] = ways[start]
                elif candidate == best[end]:
                    ways[end] = (ways[end] + ways[start]) % MOD

    return best[n], ways[n]


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return

    s = data[0].decode()
    limit = int(data[1])
    print(*minimum_partitions(s, limit))


if __name__ == "__main__":
    main()
