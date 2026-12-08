#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<long long> registrations(n);

    long long sum = 0;

    for (int i = 0; i < n; i++) {
        cin >> registrations[i];

        sum += registrations[i];

        if (i > 0) {
            cout << " ";
        }

        cout << sum;
    }

    return 0;
}