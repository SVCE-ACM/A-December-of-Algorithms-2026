#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;

int main() {
    int n;
    cin >> n;

    vector<int> locations(n);

    for (int i = 0; i < n; i++) {
        cin >> locations[i];
    }

    int start, finish, fuel;
    cin >> start >> finish >> fuel;

    vector<vector<int>> dp(n, vector<int>(fuel + 1, 0));

    for (int f = 0; f <= fuel; f++) {
        for (int i = 0; i < n; i++) {
            long long ways = (i == finish) ? 1 : 0;

            for (int j = 0; j < n; j++) {
                if (i == j) continue;

                int cost = abs(locations[i] - locations[j]);

                if (cost <= f) {
                    ways = (ways + dp[j][f - cost]) % MOD;
                }
            }

            dp[i][f] = ways;
        }
    }

    cout << dp[start][fuel];

    return 0;
}