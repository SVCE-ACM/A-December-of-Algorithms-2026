#include <iostream>
#include <string>
#include <unordered_map>
using namespace std;

int main() {

    string s;
    cin >> s;

    unordered_map<char, int> roman = {
        {'I', 1},
        {'V', 5},
        {'X', 10},
        {'L', 50},
        {'C', 100},
        {'D', 500},
        {'M', 1000}
    };

    int number = 0;

    for (int i = 0; i < s.length(); i++) {

        if (i + 1 < s.length() &&
            roman[s[i]] < roman[s[i + 1]]) {

            number -= roman[s[i]];

        } else {

            number += roman[s[i]];

        }
    }

    int digitSum = 0;
    int temp = number;

    while (temp > 0) {
        digitSum += temp % 10;
        temp /= 10;
    }

    cout << number << " " << digitSum << endl;

    return 0;
}