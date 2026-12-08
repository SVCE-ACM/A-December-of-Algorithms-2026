#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    vector<vector<int>> adj(n);
    vector<int> indegree(n, 0);

    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;

        adj[a].push_back(b);
        indegree[b]++;
    }

    priority_queue<int, vector<int>, greater<int>> pq;

    for (int i = 0; i < n; i++) {
        if (indegree[i] == 0) {
            pq.push(i);
        }
    }

    vector<int> order;

    while (!pq.empty()) {
        int u = pq.top();
        pq.pop();

        order.push_back(u);

        for (int v : adj[u]) {
            indegree[v]--;

            if (indegree[v] == 0) {
                pq.push(v);
            }
        }
    }

    if (order.size() != n) {
        cout << -1;
    } else {
        for (int i = 0; i < n; i++) {
            if (i > 0) cout << " ";
            cout << order[i];
        }
    }

    return 0;
}