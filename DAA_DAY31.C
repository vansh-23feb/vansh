
#include <stdio.h>
#include <string.h>

int main()
{
    char s[100], p[100];
    int freq1[256] = {0};
    int freq2[256] = {0};
    int n, m, i, j;
    int found = 0;

    printf("Enter main string: ");
    scanf("%99s", s);

    printf("Enter pattern string: ");
    scanf("%99s", p);

    n = strlen(s);
    m = strlen(p);

    if(m > n)
    {
        printf("No anagrams found.\n");
        return 0;
    }

    // Count frequency of pattern characters
    for(i = 0; i < m; i++)
    {
        freq2[(unsigned char)p[i]]++;
    }

    // Check each window of size m
    for(i = 0; i <= n - m; i++)
    {
        // Reset frequency array
        for(j = 0; j < 256; j++)
        {
            freq1[j] = 0;
        }

        // Count characters in current window
        for(j = i; j < i + m; j++)
        {
            freq1[(unsigned char)s[j]]++;
        }

        // Compare both frequency arrays
        for(j = 0; j < 256; j++)
        {
            if(freq1[j] != freq2[j])
            {
                break;
            }
        }

        if(j == 256)
        {
            printf("Anagram found at index: %d\n", i);
            found = 1;
        }
    }

    if(found == 0)
    {
        printf("No anagrams found.\n");
    }

    return 0;
}
