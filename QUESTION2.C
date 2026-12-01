
#include <stdio.h>

int main() {
    int arr[100], size, i, j, frequency;

    printf("Enter size: ");
    scanf("%d", &size);

    printf("Enter elements: ");
    for (i = 0; i < size; i++)
        scanf("%d", &arr[i]);

    for (i = 0; i < size; i++) {
        frequency = 1;

        if (arr[i] == -1)
            continue;

        for (j = i + 1; j < size; j++) {
            if (arr[i] == arr[j]) {
                frequency++;
                arr[j] = -1;
            }
        }

        printf("%d = %d times\n", arr[i], frequency);
    }

    return 0;
}
