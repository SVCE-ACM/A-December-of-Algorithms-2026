#include <iostream>
#include <string>
#include <cctype>
using namespace std;

int main() {
    string password;
    getline(cin, password);

    int left = 0;
    int right = password.length() - 1;

    while (left < right) {
        while (left < right && !isalnum((unsigned char)password[left])) {
            left++;
        }

        while (left < right && !isalnum((unsigned char)password[right])) {
            right--;
        }

        if (tolower((unsigned char)password[left]) != tolower((unsigned char)password[right])) {
            cout << "false";
            return 0;
        }

        left++;
        right--;
    }

    cout << "true";

    return 0;
}