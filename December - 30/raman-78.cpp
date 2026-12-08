#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>
using namespace std;

struct Node {
    int val;
    int left = -1;
    int right = -1;
};

int main() {
    int n;
    cin >> n;

    vector<int> values(n);

    for (int i = 0; i < n; i++) {
        cin >> values[i];
    }

    if (values[0] == -1) {
        return 0;
    }

    vector<Node> tree;
    tree.push_back({values[0], -1, -1});

    queue<int> q;
    q.push(0);

    int pos = 1;

    while (!q.empty() && pos < n) {
        int parent = q.front();
        q.pop();

        if (pos < n) {
            if (values[pos] != -1) {
                int child = tree.size();
                tree.push_back({values[pos], -1, -1});
                tree[parent].left = child;
                q.push(child);
            }
            pos++;
        }

        if (pos < n) {
            if (values[pos] != -1) {
                int child = tree.size();
                tree.push_back({values[pos], -1, -1});
                tree[parent].right = child;
                q.push(child);
            }
            pos++;
        }
    }

    int size = tree.size();

    vector<int> order;
    queue<int> bfs;

    bfs.push(0);

    while (!bfs.empty()) {
        int u = bfs.front();
        bfs.pop();

        order.push_back(u);

        if (tree[u].left != -1) {
            bfs.push(tree[u].left);
        }

        if (tree[u].right != -1) {
            bfs.push(tree[u].right);
        }
    }

    vector<long long> gain(size, 0);

    long long answer = LLONG_MIN;

    for (int i = size - 1; i >= 0; i--) {
        int u = order[i];

        long long leftGain = 0;
        long long rightGain = 0;

        if (tree[u].left != -1) {
            leftGain = max(0LL, gain[tree[u].left]);
        }

        if (tree[u].right != -1) {
            rightGain = max(0LL, gain[tree[u].right]);
        }

        long long value = tree[u].val;

        answer = max(answer, value + leftGain + rightGain);

        gain[u] = value + max(leftGain, rightGain);
    }

    cout << answer;

    return 0;
}