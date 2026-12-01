
#include <stdio.h>

int main()
{
    int arr[100], n, i, j, k;
    int temp, left, right, sum;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter array elements: ");
    for(i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    // Sort array in ascending order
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

    printf("Unique triplets are:\n");

    int found = 0;

    for(i = 0; i < n - 2; i++)
    {
        // Skip duplicate first elements
        if(i > 0 && arr[i] == arr[i - 1])
            continue;

        left = i + 1;
        right = n - 1;

        while(left < right)
        {
            sum = arr[i] + arr[left] + arr[right];

            if(sum == 0)
            {
                printf("%d %d %d\n",
                       arr[i], arr[left], arr[right]);

                found = 1;

                left++;
                right--;

                // Skip duplicate elements
                while(left < right &&
                      arr[left] == arr[left - 1])
                    left++;

                while(left < right &&
                      arr[right] == arr[right + 1])
                    right--;
            }
            else if(sum < 0)
            {
                left++;
            }
            else
            {
                right--;
            }
        }
    }

    if(found == 0)
    {
        printf("No triplets found.\n");
    }

    return 0;
}
