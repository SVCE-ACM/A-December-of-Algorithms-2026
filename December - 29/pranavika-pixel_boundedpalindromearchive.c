
#include <stdio.h>
#include <string.h>

#define MAX 2005
#define MOD 1000000007
#define INF 1000000000

char s[MAX];
int palindrome[MAX][MAX];
int dp[MAX];
long long ways[MAX];

int main()
{
    int L;
    scanf("%2000s %d", s, &L);

    int n = strlen(s);

    // Check palindromes
    for (int i = n - 1; i >= 0; i--) {
        for (int j = i; j < n; j++) {

            if (s[i] == s[j] &&
                (j - i < 2 || palindrome[i + 1][j - 1])) {
                palindrome[i][j] = 1;
            }
        }
    }

    // Initialize DP
    for (int i = 0; i <= n; i++)
        dp[i] = INF;

    dp[0] = 0;
    ways[0] = 1;

    // Minimum palindrome partition
    for (int i = 1; i <= n; i++) {

        for (int j = i - 1; j >= 0 && i - j <= L; j--) {

            if (palindrome[j][i - 1]) {

                int candidate = dp[j] + 1;

                if (candidate < dp[i]) {
                    dp[i] = candidate;
                    ways[i] = ways[j];
                }
                else if (candidate == dp[i]) {
                    ways[i] = (ways[i] + ways[j]) % MOD;
                }
            }
        }
    }

    printf("%d %lld\n", dp[n], ways[n]);

    return 0;
}
