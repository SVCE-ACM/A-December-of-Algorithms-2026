#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<int> speed(n);

    for (int i = 0; i < n; i++) {
        cin >> speed[i];
    }

    int i = 1;

    while (i < n && speed[i] > speed[i - 1]) {
        i++;
    }

    if (i == 1 || i == n) {
        cout << "false";
        return 0;
    }

    while (i < n && speed[i] < speed[i - 1]) {
        i++;
    }

    if (i == n) {
        cout << "false";
        return 0;
    }

    while (i < n && speed[i] > speed[i - 1]) {
        i++;
    }

    cout << (i == n ? "true" : "false");

    return 0;
}