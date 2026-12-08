#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <climits>
using namespace std;

int main() {
    int m, n;
    cin >> m >> n;

    vector<int> a(m), b(n);

    for (int i = 0; i < m; i++) {
        cin >> a[i];
    }

    for (int i = 0; i < n; i++) {
        cin >> b[i];
    }

    if (m > n) {
        swap(a, b);
        swap(m, n);
    }

    int low = 0, high = m;
    int total = m + n;

    while (low <= high) {
        int cutA = (low + high) / 2;
        int cutB = (total + 1) / 2 - cutA;

        int leftA = (cutA == 0) ? INT_MIN : a[cutA - 1];
        int rightA = (cutA == m) ? INT_MAX : a[cutA];

        int leftB = (cutB == 0) ? INT_MIN : b[cutB - 1];
        int rightB = (cutB == n) ? INT_MAX : b[cutB];

        if (leftA <= rightB && leftB <= rightA) {
            double median;

            if (total % 2 == 1) {
                median = max(leftA, leftB);
            } else {
                median = (max(leftA, leftB) + (double)min(rightA, rightB)) / 2.0;
            }

            cout << fixed << setprecision(5) << median;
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