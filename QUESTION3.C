
#include <stdio.h>

int main() {
    int size1, size2;

    printf("Enter size of array 1: ");
    scanf("%d", &size1);

    int arr1[size1];

    printf("Enter sorted elements of array 1: ");
    for(int i = 0; i < size1; i++)
        scanf("%d", &arr1[i]);

    printf("Enter size of array 2: ");
    scanf("%d", &size2);

    int arr2[size2], result[size1 + size2];

    printf("Enter sorted elements of array 2: ");
    for(int i = 0; i < size2; i++)
        scanf("%d", &arr2[i]);

    int i = 0, j = 0, k = 0;

    while(i < size1 && j < size2)
        result[k++] = (arr1[i] < arr2[j]) ? arr1[i++] : arr2[j++];

    while(i < size1)
        result[k++] = arr1[i++];

    while(j < size2)
        result[k++] = arr2[j++];

    printf("Merged sorted array: ");

    for(i = 0; i < k; i++)
        printf("%d ", result[i]);

    printf("\n");

    return 0;
}
