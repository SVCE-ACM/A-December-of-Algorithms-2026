#include <iostream>
#include <vector>
using namespace std;
int main() {
    int n, target;
    cin >> n;
    vector<int> points(n);
    for (int i = 0; i < n; i++) {
        cin >> points[i];
    }
    cin >> target;
    int count = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 2; j < n; j++) {

            if (points[i] + points[j] == target) {
                count++;
            }

        }
    }
    cout << count << endl;
    return 0;
}