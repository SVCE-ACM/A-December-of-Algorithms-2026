#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

int main() {
    int L, m;
    cin >> L >> m;

    vector<int> cuts(m + 2);

    cuts[0] = 0;
    cuts[m + 1] = L;

    for (int i = 1; i <= m; i++) {
        cin >> cuts[i];
    }

    sort(cuts.begin(), cuts.end());

    vector<vector<long long>> dp(m + 2, vector<long long>(m + 2, 0));

    for (int len = 2; len <= m + 1; len++) {
        for (int i = 0; i + len <= m + 1; i++) {
            int j = i + len;

            dp[i][j] = LLONG_MAX;

            for (int k = i + 1; k < j; k++) {
                long long cost = dp[i][k] + dp[k][j];
                long long segmentLength = cuts[j] - cuts[i];

                cost += segmentLength * segmentLength;

                dp[i][j] = min(dp[i][j], cost);
            }
        }
    }

    cout << dp[0][m + 1];

    return 0;
}
