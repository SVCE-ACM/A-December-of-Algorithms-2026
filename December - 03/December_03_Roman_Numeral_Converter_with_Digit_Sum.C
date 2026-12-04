#include <stdio.h>
#include <string.h>

int value(char c) {
    switch (c) {
        case 'I': return 1;
        case 'V': return 5;
        case 'X': return 10;
        case 'L': return 50;
        case 'C': return 100;
        case 'D': return 500;
        case 'M': return 1000;
    }
    return 0;
}

int main(void) {
    char s[32];
    scanf("%31s", s);

    int len = strlen(s);
    int total = 0, prev = 0;

    for (int i = len - 1; i >= 0; i--) {
        int cur = value(s[i]);
        if (cur < prev) total -= cur;
        else            total += cur;
        prev = cur;
    }

    int digitSum = 0;
    for (int t = total; t > 0; t /= 10)
        digitSum += t % 10;

    printf("%d %d\n", total, digitSum);
    return 0;
}