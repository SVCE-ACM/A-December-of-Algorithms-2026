#include <iostream>
#include <vector>
#include <climits>
using namespace std;

int main() {
    int n;
    long long x;
    cin >> n >> x;

    vector<int> arr(n);

    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    int left = 0;
    long long sum = 0;
    int minLength = INT_MAX;

    for (int right = 0; right < n; right++) {
        sum += arr[right];

        while (sum > x) {
            minLength = min(minLength, right - left + 1);
            sum -= arr[left];
            left++;
        }
    }

    if (minLength == INT_MAX) {
        cout << 0;
    } else {
        cout << minLength;
    }

    return 0;
}