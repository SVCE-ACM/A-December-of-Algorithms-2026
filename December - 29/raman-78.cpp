#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

const int MOD = 1000000007;
const int INF = 1000000000;

int main() {
    string s;
    int L;

    cin >> s >> L;

    int n = s.size();

    vector<vector<bool>> palindrome(n, vector<bool>(n, false));

    for (int i = n - 1; i >= 0; i--) {
        for (int j = i; j < n; j++) {
            if (s[i] == s[j] &&
                (j - i < 2 || palindrome[i + 1][j - 1])) {
                palindrome[i][j] = true;
            }
        }
    }

    vector<int> dp(n + 1, INF);
    vector<int> ways(n + 1, 0);

    dp[0] = 0;
    ways[0] = 1;

    for (int i = 1; i <= n; i++) {
        for (int len = 1; len <= L && len <= i; len++) {
            int j = i - len;

            if (palindrome[j][i - 1]) {
                int candidate = dp[j] + 1;

                if (candidate < dp[i]) {
                    dp[i] = candidate;
                    ways[i] = ways[j];
                } else if (candidate == dp[i]) {
                    ways[i] = (ways[i] + ways[j]) % MOD;
                }
            }
        }
    }

    cout << dp[n] << " " << ways[n];

    return 0;
}