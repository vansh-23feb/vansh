
#include <stdio.h>

int main()
{
    int n;
    int low, high, mid;
    int result = 0;

    printf("Enter a number: ");
    scanf("%d", &n);

    if(n < 0)
    {
        printf("Square root of a negative number is not real.\n");
        return 0;
    }

    low = 0;
    high = n;

    while(low <= high)
    {
        mid = low + (high - low) / 2;

        if(mid <= n / mid && mid != 0)
        {
            result = mid;
            low = mid + 1;
        }
        else if(mid == 0)
        {
            result = 0;
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }

    printf("Square root of %d = %d\n", n, result);

    return 0;
}
