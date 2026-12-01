
#include <stdio.h>

int removeDuplicates(int arr[], int n)
{
    if (n == 0)
        return 0;

    int j = 0;

    for (int i = 1; i < n; i++)
    {
        if (arr[i] != arr[j])
        {
            j++;
            arr[j] = arr[i];
        }
    }

    return j + 1;
}

int main()
{
    int arr[100], n;

    printf("Enter array size: ");
    scanf("%d", &n);

    printf("Enter sorted array elements: ");

    for (int i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    int k = removeDuplicates(arr, n);

    printf("Array after removing duplicates: ");

    for (int i = 0; i < k; i++)
    {
        printf("%d ", arr[i]);
    }

    printf("\nNumber of unique elements: %d", k);

    return 0;
}
