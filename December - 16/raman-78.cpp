#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

const int MOD = 1000000007;
const int INF = 1000000000;

int main() {
    int n, target;
    cin >> n >> target;

    vector<int> capacity(n);

    for (int i = 0; i < n; i++) {
        cin >> capacity[i];
    }

    vector<int> dp(target + 1, INF);
    vector<long long> ways(target + 1, 0);

    dp[0] = 0;
    ways[0] = 1;

    for (int coin : capacity) {
        for (int j = coin; j <= target; j++) {
            if (dp[j - coin] != INF) {
                dp[j] = min(dp[j], dp[j - coin] + 1);
            }

            ways[j] = (ways[j] + ways[j - coin]) % MOD;
        }
    }

    if (dp[target] == INF) {
        cout << "-1 0";
    } else {
        cout << dp[target] << " " << ways[target];
    }

    return 0;
}