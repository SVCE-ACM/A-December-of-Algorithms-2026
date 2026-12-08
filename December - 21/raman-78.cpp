#include <iostream>
#include <unordered_map>
using namespace std;

int main() {
    int n;
    long long k;
    cin >> n >> k;

    unordered_map<long long, long long> freq;

    freq[0] = 1;

    long long prefixSum = 0;
    long long count = 0;

    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;

        prefixSum += x;

        count += freq[prefixSum - k];

        freq[prefixSum]++;
    }

    cout << count;

    return 0;
}