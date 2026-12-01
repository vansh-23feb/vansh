
#include <stdio.h>
#include <string.h>

int main()
{
    char s[100];
    int i, j, k;
    int maxLength = 0;
    int start = 0;

    printf("Enter a string: ");
    scanf("%99s", s);

    int n = strlen(s);

    for (i = 0; i < n; i++)
    {
        int visited[256] = {0};

        for (j = i; j < n; j++)
        {
            if (visited[(unsigned char)s[j]] == 1)
            {
                break;
            }

            visited[(unsigned char)s[j]] = 1;

            if (j - i + 1 > maxLength)
            {
                maxLength = j - i + 1;
                start = i;
            }
        }
    }

    printf("Longest substring: ");

    for (k = start; k < start + maxLength; k++)
    {
        printf("%c", s[k]);
    }

    printf("\nLength: %d", maxLength);

    return 0;
}
