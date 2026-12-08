#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;
int main() {
    int n, m, k;
    cin >> n >> m >> k;
    vector<int> a(n), b(m);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    for (int i = 0; i < m; i++) {
        cin >> b[i];
    }
    if (n > m) {
        swap(a, b);
        swap(n, m);
    }
    int low = max(0, k - m);
    int high = min(k, n);
    while (low <= high) {
        int cutA = low + (high - low) / 2;
        int cutB = k - cutA;
        int leftA = (cutA == 0) ? INT_MIN : a[cutA - 1];
        int leftB = (cutB == 0) ? INT_MIN : b[cutB - 1];
        int rightA = (cutA == n) ? INT_MAX : a[cutA];
        int rightB = (cutB == m) ? INT_MAX : b[cutB];
        if (leftA <= rightB && leftB <= rightA) {
            cout << max(leftA, leftB) << endl;
            return 0;
        }
        if (leftA > rightB) {
            high = cutA - 1;
        } else {
            low = cutA + 1;
        }
    }
    return 0;
}