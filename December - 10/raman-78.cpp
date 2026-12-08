#include <iostream>
#include <vector>
#include <unordered_set>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    vector<int> order(n);
    unordered_set<int> friends;

    for (int i = 0; i < n; i++) {
        cin >> order[i];
    }

    for (int i = 0; i < m; i++) {
        int id;
        cin >> id;
        friends.insert(id);
    }

    bool first = true;

    for (int i = 0; i < n; i++) {
        if (friends.count(order[i])) {
            if (!first) cout << " ";
            cout << order[i];
            first = false;
        }
    }

    return 0;
}