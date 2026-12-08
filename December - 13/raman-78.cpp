#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<int> arr(n);

    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    sort(arr.begin(), arr.end());

    long long count = 0;

    for (int i = 0; i < n - 2; i++) {
        if (i > 0 && arr[i] == arr[i - 1]) {
            continue;
        }

        int left = i + 1;
        int right = n - 1;

        while (left < right) {
            long long sum = (long long)arr[i] + arr[left] + arr[right];

            if (sum == 0) {
                count++;

                int leftValue = arr[left];
                int rightValue = arr[right];

                while (left < right && arr[left] == leftValue) {
                    left++;
                }

                while (left < right && arr[right] == rightValue) {
                    right--;
                }
            }
            else if (sum < 0) {
                left++;
            }
            else {
                right--;
            }
        }
    }

    cout << count;

    return 0;
}