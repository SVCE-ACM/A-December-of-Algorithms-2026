#include <iostream>
#include <string>
#include <algorithm>
#include <unordered_map>
using namespace std;

int main() {
    int n;
    cin >> n;

    unordered_map<string, int> groups;

    for (int i = 0; i < n; i++) {
        string word;
        cin >> word;

        sort(word.begin(), word.end());
        groups[word]++;
    }

    int totalGroups = groups.size();
    int largestGroup = 0;

    for (auto &group : groups) {
        largestGroup = max(largestGroup, group.second);
    }

    cout << totalGroups << " " << largestGroup;

    return 0;
}