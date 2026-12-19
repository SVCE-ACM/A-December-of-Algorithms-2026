#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, D;
    long long T;
    cin >> N >> T >> D;
    vector<long long> A(N);
    for (auto &x : A) cin >> x;

    int gap = max(1LL, D);
    unordered_map<long long, int> first;
    for (int j = gap; j < N; ++j) {
        first.emplace(A[j - gap], j - gap);
        auto it = first.find(T - A[j]);
        if (it != first.end()) {
            cout << it->second << ' ' << j << '\n';
            return 0;
        }
    }
    cout << "-1 -1\n";
}
