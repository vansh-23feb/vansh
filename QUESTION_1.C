
#include <stdio.h>
#include <limits.h>

int main() {
    int n;
    printf("Enter number of elements: ");
    scanf("%d", &n);

    int a[n], largest = INT_MIN, second = INT_MIN;

    printf("Enter array elements: ");

    for(int i = 0; i < n; i++) {
        scanf("%d", &a[i]);

        if(a[i] > largest) {
            second = largest;
            largest = a[i];
        }
        else if(a[i] > second && a[i] < largest) {
            second = a[i];
        }
    }

    if(second == INT_MIN)
        printf("No second largest distinct element.\n");
    else
        printf("Second largest distinct element: %d\n", second);

    return 0;
}
