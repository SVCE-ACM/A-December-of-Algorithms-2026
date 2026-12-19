import sys
def kth_element(a, b, k):
    if len(a) > len(b):
        a, b = b, a

    n = len(a)
    m = len(b)
    if not 1 <= k <= n + m:
        raise ValueError("k must be between 1 and the combined array length")

    low = max(0, k - m)
    high = min(k, n)

    while low <= high:
        take_a = (low + high) // 2
        take_b = k - take_a

        left_a = a[take_a - 1] if take_a > 0 else float("-inf")
        right_a = a[take_a] if take_a < n else float("inf")
        left_b = b[take_b - 1] if take_b > 0 else float("-inf")
        right_b = b[take_b] if take_b < m else float("inf")

        if left_a <= right_b and left_b <= right_a:
            return int(max(left_a, left_b))
        if left_a > right_b:
            high = take_a - 1
        else:
            low = take_a + 1

    raise ValueError("Input arrays must be sorted in non-decreasing order")


def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return

    n, m, k = data[:3]
    a = data[3 : 3 + n]
    b = data[3 + n : 3 + n + m]
    print(kth_element(a, b, k))


if __name__ == "__main__":
    main()
