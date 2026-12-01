
#include <stdio.h>

void reverse(int arr[], int start, int end) {
    while(start < end) {
        int temp = arr[start];
        arr[start++] = arr[end];
        arr[end--] = temp;
    }
}

int main() {
    int size, rotate;

    printf("Enter size of array: ");
    scanf("%d", &size);

    int arr[size];

    printf("Enter elements: ");
    for(int i = 0; i < size; i++)
        scanf("%d", &arr[i]);

    printf("Enter K: ");
    scanf("%d", &rotate);

    rotate = rotate % size;

    reverse(arr, 0, size - 1);
    reverse(arr, 0, rotate - 1);
    reverse(arr, rotate, size - 1);

    printf("Output: ");
    for(int i = 0; i < size; i++)
        printf("%d ", arr[i]);

    printf("\n");

    return 0;
}
