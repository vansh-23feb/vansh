
#include <stdio.h>
#include <string.h>

int main()
{
    char str[100], sub[100];
    int count[256] = {0};
    int i;

    printf("Enter main string: ");
    scanf("%99s", str);

    printf("Enter substring: ");
    scanf("%99s", sub);

    if (strlen(str) != strlen(sub))
    {
        printf("Not an Anagram");
        return 0;
    }

    for (i = 0; str[i] != '\0'; i++)
    {
        count[(unsigned char)str[i]]++;
        count[(unsigned char)sub[i]]--;
    }

    for (i = 0; i < 256; i++)
    {
        if (count[i] != 0)
        {
            printf("Not an Anagram");
            return 0;
        }
    }

    printf("Anagram");

    return 0;
}
