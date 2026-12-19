import sys


def count_non_adjacent_pairs(points, target):
    """Count index pairs (i, j) with j - i > 1 and points[i] + points[j] == target."""
    eligible = {}
    count = 0

    for j in range(2, len(points)):
        value = points[j - 2]
        eligible[value] = eligible.get(value, 0) + 1
        count += eligible.get(target - points[j], 0)

    return count


def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return

    n = data[0]
    points = data[1 : n + 1]
    target = data[n + 1]
    print(count_non_adjacent_pairs(points, target))


if __name__ == "__main__":
    main()
