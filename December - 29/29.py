print("BOUNDED PALINDROME ARCHIVE")

MOD = 1000000007

s = input("Enter the lowercase string: ")
limit = int(input("Enter the maximum palindrome segment length: "))

n = len(s)

# Check whether each substring is a palindrome
palindrome = [[False] * n for _ in range(n)]

for i in range(n):
    palindrome[i][i] = True

for length in range(2, n + 1):

    for left in range(n - length + 1):

        right = left + length - 1

        if s[left] == s[right]:

            if length == 2 or palindrome[left + 1][right - 1]:
                palindrome[left][right] = True

# dp[i] = minimum segments needed for first i characters
dp = [float('inf')] * (n + 1)

# ways[i] = number of optimal partitions of first i characters
ways = [0] * (n + 1)

dp[0] = 0
ways[0] = 1

for end in range(1, n + 1):

    for length in range(1, min(limit, end) + 1):

        start = end - length

        if palindrome[start][end - 1]:

            candidate = dp[start] + 1

            if candidate < dp[end]:

                dp[end] = candidate
                ways[end] = ways[start]

            elif candidate == dp[end]:

                ways[end] = (ways[end] + ways[start]) % MOD

print(dp[n], ways[n])
