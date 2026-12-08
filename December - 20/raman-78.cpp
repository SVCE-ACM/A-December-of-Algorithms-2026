#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<pair<long long, long long>> intervals(n);

    for (int i = 0; i < n; i++) {
        cin >> intervals[i].first >> intervals[i].second;
    }

    sort(intervals.begin(), intervals.end());

    long long count = 0;
    long long totalHours = 0;

    long long start = intervals[0].first;
    long long end = intervals[0].second;

    for (int i = 1; i < n; i++) {
        if (intervals[i].first <= end) {
            end = max(end, intervals[i].second);
        } else {
            count++;
            totalHours += end - start + 1;

            start = intervals[i].first;
            end = intervals[i].second;
        }
    }

    count++;
    totalHours += end - start + 1;

    cout << count << " " << totalHours;

    return 0;
}