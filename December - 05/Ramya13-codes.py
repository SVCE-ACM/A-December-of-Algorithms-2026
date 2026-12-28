import sys

def main():
    data = sys.stdin.read().split()
    n, t, d = int(data[0]), int(data[1]), int(data[2])
    a = list(map(int, data[3:3 + n]))

    first = {}
    for j in range(d, n):
        v = a[j - d]
        if v not in first:
            first[v] = j - d
        need = t - a[j]
        if need in first:
            print(first[need], j)
            return
    print("-1 -1")

main()