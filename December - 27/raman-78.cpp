#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct DSU {
    vector<int> parent, sz;
    vector<long long> width;

    DSU(int n) {
        parent.resize(n);
        sz.assign(n, 1);
        width.assign(n, 0);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b) return;

        if (sz[a] < sz[b]) {
            swap(a, b);
        }

        parent[b] = a;
        sz[a] += sz[b];
        width[a] += width[b];
    }
};

int main() {
    int n, p;
    cin >> n >> p;

    vector<long long> h(n), w(n);

    for (int i = 0; i < n; i++) {
        cin >> h[i];
    }

    for (int i = 0; i < n; i++) {
        cin >> w[i];
    }

    vector<int> order(n);

    for (int i = 0; i < n; i++) {
        order[i] = i;
    }

    sort(order.begin(), order.end(), [&](int a, int b) {
        return h[a] > h[b];
    });

    DSU dsu(n);
    vector<bool> active(n, false);

    long long answer = 0;

    for (int i = 0; i < n;) {
        int j = i;

        while (j < n && h[order[j]] == h[order[i]]) {
            int x = order[j];
            active[x] = true;
            dsu.width[x] = w[x];
            j++;
        }

        for (int k = i; k < j; k++) {
            int x = order[k];

            if (x > 0 && active[x - 1]) {
                dsu.unite(x, x - 1);
            }

            if (x + 1 < n && active[x + 1]) {
                dsu.unite(x, x + 1);
            }
        }

        if (active[p]) {
            int root = dsu.find(p);
            long long area = h[order[i]] * dsu.width[root];
            answer = max(answer, area);
        }

        i = j;
    }

    cout << answer;

    return 0;
}