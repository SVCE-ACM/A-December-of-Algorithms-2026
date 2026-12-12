print("REACTOR ROD - SQUARED CUTTING COST")

L, m = map(int, input("Enter rod length and number of cuts: ").split())

cuts = []

if m > 0:
    cuts = list(map(int, input("Enter the cutting positions: ").split()))

cuts = [0] + sorted(cuts) + [L]

dp = [[0] * (m + 2) for _ in range(m + 2)]

# Interval dynamic programming
for length in range(2, m + 2):

    for left in range(m + 2 - length):

        right = left + length
        dp[left][right] = float('inf')

        segment_cost = (cuts[right] - cuts[left]) ** 2

        for k in range(left + 1, right):

            cost = (
                dp[left][k] +
                dp[k][right] +
                segment_cost
            )

            dp[left][right] = min(dp[left][right], cost)

print(dp[0][m + 1])
