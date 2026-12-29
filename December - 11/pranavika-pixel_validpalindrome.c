#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main()
{
    char s[200001];

    fgets(s, sizeof(s), stdin);

    int left = 0;
    int right = strlen(s) - 1;

    while (left < right)
    {
        while (left < right && !isalnum((unsigned char)s[left]))
            left++;

        while (left < right && !isalnum((unsigned char)s[right]))
            right--;

        if (tolower((unsigned char)s[left]) !=
            tolower((unsigned char)s[right]))
        {
            printf("false");
            return 0;
        }

        left++;
        right--;
    }

    printf("true");

    return 0;
}