
#include <stdio.h>

int main()
{
    int nums[100], n, temp;

    printf("Enter array size: ");
    scanf("%d", &n);

    printf("Enter array elements: ");

    for (int i = 0; i < n; i++)
    {
        scanf("%d", &nums[i]);
    }

    int left = 0;
    int right = n - 1;

    while (left < right)
    {
        if (nums[left] % 2 == 0)
        {
            left++;
        }
        else if (nums[right] % 2 != 0)
        {
            right--;
        }
        else
        {
            temp = nums[left];
            nums[left] = nums[right];
            nums[right] = temp;

            left++;
            right--;
        }
    }

    printf("Rearranged array: ");

    for (int i = 0; i < n; i++)
    {
        printf("%d ", nums[i]);
    }

    return 0;
}
