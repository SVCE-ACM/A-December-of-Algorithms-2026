print("FUEL CELL COMBINATIONS")

MOD = 1000000007
INF = float('inf')

n, target = map(int, input("Enter number of capacities and target charge: ").split())

coins = list(map(int, input("Enter the fuel cell capacities: ").split()))

# Minimum number of cells
minimum = [INF] * (target + 1)
minimum[0] = 0

for coin in coins:
    for amount in range(coin, target + 1):
        minimum[amount] = min(
            minimum[amount],
            minimum[amount - coin] + 1
        )

# Count all unordered combinations
ways = [0] * (target + 1)
ways[0] = 1

for coin in coins:
    for amount in range(coin, target + 1):
        ways[amount] = (ways[amount] + ways[amount - coin]) % MOD

if minimum[target] == INF:
    print("-1 0")
else:
    print(minimum[target], ways[target])
    