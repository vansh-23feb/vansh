
#include <stdio.h>

// 1. Using Bubble Sort
int usingSorting(int arr[], int n, int k)
{
    int temp, a[100];

    for (int i = 0; i < n; i++)
        a[i] = arr[i];

    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (a[j] < a[j + 1])
            {
                temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }
    }

    return a[k - 1];
}

// 2. Without Sorting
int withoutSorting(int arr[], int n, int k)
{
    int visited[100] = {0};
    int max, index = -1;

    for (int count = 1; count <= k; count++)
    {
        index = -1;

        for (int i = 0; i < n; i++)
        {
            if (!visited[i])
            {
                if (index == -1 || arr[i] > arr[index])
                    index = i;
            }
        }

        visited[index] = 1;
    }

    return arr[index];
}

// 3. Quickselect Algorithm
int quickSelect(int arr[], int low, int high, int k)
{
    int pivot = arr[(low + high) / 2];
    int i = low, lt = low, gt = high;

    while (i <= gt)
    {
        if (arr[i] < pivot)
        {
            int temp = arr[i];
            arr[i] = arr[lt];
            arr[lt] = temp;
            i++;
            lt++;
        }
        else if (arr[i] > pivot)
        {
            int temp = arr[i];
            arr[i] = arr[gt];
            arr[gt] = temp;
            gt--;
        }
        else
        {
            i++;
        }
    }

    if (k < lt)
        return quickSelect(arr, low, lt - 1, k);

    else if (k > gt)
        return quickSelect(arr, gt + 1, high, k);

    else
        return pivot;
}

// Main Function
int main()
{
    int arr[100], n, k, choice;
    int result;

    printf("Enter array size: ");
    scanf("%d", &n);

    if (n < 1 || n > 100)
    {
        printf("Invalid array size");
        return 0;
    }

    printf("Enter array elements: ");

    for (int i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    do
    {
        printf("\n\n----- MENU -----\n");
        printf("1. Using Sorting\n");
        printf("2. Without Sorting\n");
        printf("3. Optimal Approach (Quickselect)\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice >= 1 && choice <= 3)
        {
            printf("Enter value of k: ");
            scanf("%d", &k);

            if (k < 1 || k > n)
            {
                printf("Invalid value of k");
                continue;
            }
        }

        switch (choice)
        {
            case 1:
                result = usingSorting(arr, n, k);
                printf("Kth Largest Element = %d", result);
                break;

            case 2:
                result = withoutSorting(arr, n, k);
                printf("Kth Largest Element = %d", result);
                break;

            case 3:
            {
                int a[100];

                for (int i = 0; i < n; i++)
                    a[i] = arr[i];

                result = quickSelect(a, 0, n - 1, n - k);

                printf("Kth Largest Element = %d", result);
                break;
            }

            case 4:
                printf("Exiting Program...");
                break;

            default:
                printf("Invalid Choice!");
        }

    } while (choice != 4);

    return 0;
}
