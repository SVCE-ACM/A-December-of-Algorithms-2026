
#include <bits/stdc++.h>
using namespace std;

long long minCutCost(int L, vector<int>& cuts) {

    cuts.push_back(0);
    cuts.push_back(L);

    sort(cuts.begin(), cuts.end());

    int n = cuts.size();

    vector<vector<long long>> dp(n, vector<long long>(n, 0));

    // Length of the interval
    for (int len = 2; len < n; len++) {

        for (int i = 0; i + len < n; i++) {

            int j = i + len;

            dp[i][j] = LLONG_MAX;

            // Try every possible first cut
            for (int k = i + 1; k < j; k++) {

                long long segmentLength = cuts[j] - cuts[i];

                long long cost = segmentLength * segmentLength
                               + dp[i][k]
                               + dp[k][j];

                dp[i][j] = min(dp[i][j], cost);
            }
        }
    }

    return dp[0][n - 1];
}

int main() {

    int L, m;
    cin >> L >> m;

    vector<int> cuts(m);

    for (int i = 0; i < m; i++) {
        cin >> cuts[i];
    }

    cout << minCutCost(L, cuts) << endl;

    return 0;
}
