#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    vector<int> a(n), b(m);

    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    for (int i = 0; i < m; i++) {
        cin >> b[i];
    }

    int i = 0, j = 0;
    vector<int> result;

    while (i < n && a[i] < 0) {
        i++;
    }

    while (j < m && b[j] < 0) {
        j++;
    }

    while (i < n && j < m) {
        if (a[i] <= b[j]) {
            result.push_back(a[i]);
            i++;
        } else {
            result.push_back(b[j]);
            j++;
        }
    }

    while (i < n) {
        result.push_back(a[i]);
        i++;
    }

    while (j < m) {
        result.push_back(b[j]);
        j++;
    }

    if (result.empty()) {
        cout << "[]";
    } else {
        for (int k = 0; k < result.size(); k++) {
            if (k > 0) cout << " ";
            cout << result[k];
        }
    }

    return 0;
}