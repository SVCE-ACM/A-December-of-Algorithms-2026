#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

const long long MOD = 1000000007;

int main() {
    int n;
    cin >> n;

    vector<int> arr(n);
    vector<int> dp(n, 1);
    vector<long long> count(n, 1);

    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    int maxLength = 1;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (arr[j] < arr[i]) {
                if (dp[j] + 1 > dp[i]) {
                    dp[i] = dp[j] + 1;
                    count[i] = count[j];
                }
                else if (dp[j] + 1 == dp[i]) {
                    count[i] = (count[i] + count[j]) % MOD;
                }
            }
        }

        maxLength = max(maxLength, dp[i]);
    }

    long long totalCount = 0;

    for (int i = 0; i < n; i++) {
        if (dp[i] == maxLength) {
            totalCount = (totalCount + count[i]) % MOD;
        }
    }

    cout << maxLength << " " << totalCount;

    return 0;
}