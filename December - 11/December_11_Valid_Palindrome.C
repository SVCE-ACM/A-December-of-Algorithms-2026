#include <stdio.h>
#include <ctype.h>
#include <string.h>

int main(void)
{
    char password[200005];

    if (fgets(password, sizeof(password), stdin) == NULL)
        return 0;

    int left = 0;
    int right = (int)strlen(password) - 1;

    while (left < right)
    {
        while (left < right && !isalnum((unsigned char)password[left]))
            left++;

        while (left < right && !isalnum((unsigned char)password[right]))
            right--;

        if (tolower((unsigned char)password[left]) !=
            tolower((unsigned char)password[right]))
        {
            printf("false\n");
            return 0;
        }

        left++;
        right--;
    }

    printf("true\n");
    return 0;
}
