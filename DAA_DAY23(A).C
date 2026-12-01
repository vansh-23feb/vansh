
#include <stdio.h>

void bucketSort(int arr[], int n)
{
    int bucket[10][100];
    int count[10] = {0};

    // Distribute elements into buckets
    for (int i = 0; i < n; i++)
    {
        int index = arr[i] / 10;

        if (index > 9)
            index = 9;

        bucket[index][count[index]++] = arr[i];
    }

    // Sort each bucket using Bubble Sort
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < count[i] - 1; j++)
        {
            for (int k = 0; k < count[i] - j - 1; k++)
            {
                if (bucket[i][k] > bucket[i][k + 1])
                {
                    int temp = bucket[i][k];
                    bucket[i][k] = bucket[i][k + 1];
                    bucket[i][k + 1] = temp;
                }
            }
        }
    }

    // Combine all buckets
    int pos = 0;

    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < count[i]; j++)
        {
            arr[pos++] = bucket[i][j];
        }
    }
}

int main()
{
    int arr[100], n;

    printf("Enter array size: ");
    scanf("%d", &n);

    if (n < 1 || n > 100)
    {
        printf("Invalid array size");
        return 0;
    }

    printf("Enter array elements (0-99): ");

    for (int i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);

        if (arr[i] < 0)
        {
            printf("Only non-negative numbers are allowed.");
            return 0;
        }
    }

    bucketSort(arr, n);

    printf("Sorted array: ");

    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }

    return 0;
}
