#include <iostream>
#include <vector>
#include <set>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;

    vector<long long> a(n);

    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    multiset<long long> low, high;

    int need = (k + 1) / 2;

    auto balance = [&]() {
        while ((int)low.size() > need) {
            auto it = prev(low.end());
            high.insert(*it);
            low.erase(it);
        }

        while ((int)low.size() < need && !high.empty()) {
            auto it = high.begin();
            low.insert(*it);
            high.erase(it);
        }
    };

    auto add = [&](long long x) {
        if (low.empty() || x <= *prev(low.end())) {
            low.insert(x);
        } else {
            high.insert(x);
        }

        balance();
    };

    auto remove = [&](long long x) {
        auto it = low.find(x);

        if (it != low.end()) {
            low.erase(it);
        } else {
            it = high.find(x);
            if (it != high.end()) {
                high.erase(it);
            }
        }

        balance();
    };

    long long bestMedian = 0;
    int bestIndex = 0;

    for (int i = 0; i < n; i++) {
        add(a[i]);

        if (i >= k) {
            remove(a[i - k]);
        }

        if (i >= k - 1) {
            long long median = *prev(low.end());
            int startIndex = i - k + 1;

            if (startIndex == 0 || median > bestMedian) {
                bestMedian = median;
                bestIndex = startIndex;
            }
        }
    }

    cout << bestMedian << " " << bestIndex;

    return 0;
}