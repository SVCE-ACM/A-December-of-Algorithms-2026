#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

int main() {
    int n, D;
    long long T;

    cin >> n >> T >> D;

    vector<long long> A(n);

    for (int i = 0; i < n; i++) {
        cin >> A[i];
    }

    unordered_map<long long, int> mp;

    for (int j = 0; j < n; j++) {

        int i = j - D;

        if (i >= 0) {
            if (mp.find(A[i]) == mp.end()) {
                mp[A[i]] = i;
            }
        }

        long long required = T - A[j];

        if (mp.find(required) != mp.end()) {
            cout << mp[required] << " " << j;
            return 0;
        }
    }

    cout << "-1 -1";

    return 0;
}