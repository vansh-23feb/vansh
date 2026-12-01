
#include <stdio.h>

int main() {
    int size, sum;

    printf("Enter size of array: ");
    scanf("%d", &size);

    int arr[size];

    printf("Enter elements: ");
    for(int i = 0; i < size; i++)
        scanf("%d", &arr[i]);

    printf("Enter target sum: ");
    scanf("%d", &sum);

    printf("Output: ");

    for(int i = 0; i < size; i++) {
        for(int j = i + 1; j < size; j++) {

            if(arr[i] + arr[j] == sum) {
                int duplicate = 0;

                for(int k = 0; k < i; k++) {
                    if(arr[k] == arr[i] || arr[k] == arr[j])
                        duplicate = 1;
                }

                if(!duplicate)
                    printf("(%d, %d) ", arr[i], arr[j]);
            }
        }
    }

    printf("\n");

    return 0;
}
