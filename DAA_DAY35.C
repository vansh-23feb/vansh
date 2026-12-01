
#include <stdio.h>
#include <limits.h>

int main()
{
    int arr[100], n, i;
    int first = INT_MIN;
    int second = INT_MIN;
    int third = INT_MIN;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter array elements: ");

    for(i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    for(i = 0; i < n; i++)
    {
        // Skip duplicate elements
        if(arr[i] == first ||
           arr[i] == second ||
           arr[i] == third)
        {
            continue;
        }

        if(arr[i] > first)
        {
            third = second;
            second = first;
            first = arr[i];
        }
        else if(arr[i] > second)
        {
            third = second;
            second = arr[i];
        }
        else if(arr[i] > third)
        {
            third = arr[i];
        }
    }

    if(third == INT_MIN)
    {
        printf("Third maximum does not exist.\n");
        printf("Maximum number = %d\n", first);
    }
    else
    {
        printf("Third Maximum Number = %d\n", third);
    }

    return 0;
}
