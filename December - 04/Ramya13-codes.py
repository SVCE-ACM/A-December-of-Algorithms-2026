import sys

def is_trionic(a):
    n = len(a)
    i = 0

    # Phase 1: strictly increasing
    while i + 1 < n and a[i] < a[i + 1]:
        i += 1
    if i == 0:
        return False

    # Phase 2: strictly decreasing
    p = i
    while i + 1 < n and a[i] > a[i + 1]:
        i += 1
    if i == p:
        return False

    # Phase 3: strictly increasing
    q = i
    while i + 1 < n and a[i] < a[i + 1]:
        i += 1
    if i == q:
        return False

    return i == n - 1

def main():
    data = sys.stdin.read().split()
    n = int(data[0])
    a = list(map(int, data[1:1 + n]))
    print("true" if is_trionic(a) else "false")

main()