#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <queue>
using namespace std;

const long long MOD = 1000000007;

int main() {
    string start, target;
    cin >> start >> target;

    int n;
    cin >> n;

    vector<string> words(n);

    unordered_map<string, int> id;

    for (int i = 0; i < n; i++) {
        cin >> words[i];
        id[words[i]] = i;
    }

    if (id.find(target) == id.end()) {
        cout << "-1 0";
        return 0;
    }

    int L = start.size();

    int total = (n + 1) * (L + 1);

    vector<int> dist(total, -1);
    vector<long long> ways(total, 0);

    auto getState = [&](int word, int last) {
        return word * (L + 1) + last;
    };

    int startId = n;
    int initial = getState(startId, L);

    queue<pair<int, int>> q;

    dist[initial] = 0;
    ways[initial] = 1;

    q.push({startId, L});

    int targetDist = -1;
    long long answer = 0;

    while (!q.empty()) {
        auto [u, last] = q.front();
        q.pop();

        int state = getState(u, last);
        int d = dist[state];

        if (targetDist != -1 && d >= targetDist) {
            continue;
        }

        string current = (u == startId) ? start : words[u];

        for (int p = 0; p < L; p++) {
            if (p == last) {
                continue;
            }

            char original = current[p];

            for (char c = 'a'; c <= 'z'; c++) {
                if (c == original) {
                    continue;
                }

                current[p] = c;

                auto it = id.find(current);

                if (it == id.end()) {
                    continue;
                }

                int v = it->second;
                int nextState = getState(v, p);

                if (dist[nextState] == -1) {
                    dist[nextState] = d + 1;
                    ways[nextState] = ways[state];
                    q.push({v, p});
                } else if (dist[nextState] == d + 1) {
                    ways[nextState] =
                        (ways[nextState] + ways[state]) % MOD;
                }

                if (v == id[target]) {
                    if (targetDist == -1) {
                        targetDist = d + 1;
                    }

                    if (d + 1 == targetDist) {
                        answer = (answer + ways[state]) % MOD;
                    }
                }
            }

            current[p] = original;
        }
    }

    if (targetDist == -1) {
        cout << "-1 0";
    } else {
        cout << targetDist << " " << answer;
    }

    return 0;
}