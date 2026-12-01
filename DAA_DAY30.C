
#include <stdio.h>

int main()
{
    int arr[100], n, i, j;
    int found, temp;
    
    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter array elements: ");
    for(i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    // Sort the array in ascending order
    for(i = 0; i < n - 1; i++)
    {
        for(j = 0; j < n - i - 1; j++)
        {
            if(arr[j] > arr[j + 1])
            {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    // Find the first missing positive number
    int missing = 1;

    for(i = 0; i < n; i++)
    {
        if(arr[i] == missing)
        {
            missing++;
        }
    }

    printf("First Missing Positive Number = %d\n", missing);

    return 0;
}
