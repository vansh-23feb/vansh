
#include <stdio.h>

int main()
{
    int parking[10][10];
    int rows, cols;
    int found = 0;

    printf("Enter number of rows: ");
    scanf("%d", &rows);

    printf("Enter number of columns: ");
    scanf("%d", &cols);

    if (rows < 1 || rows > 10 || cols < 1 || cols > 10)
    {
        printf("Invalid parking layout size!");
        return 0;
    }

    printf("Enter parking layout (0 = Empty, 1 = Occupied):\n");

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            scanf("%d", &parking[i][j]);

            if (parking[i][j] != 0 && parking[i][j] != 1)
            {
                printf("Invalid parking value!");
                return 0;
            }
        }
    }

    // Find first available parking spot
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (parking[i][j] == 0)
            {
                parking[i][j] = 1;
                found = 1;

                printf("\nCar parked successfully!");
                printf("\nParking position: Row %d, Column %d",
                       i + 1, j + 1);

                break;
            }
        }

        if (found == 1)
            break;
    }

    if (found == 0)
    {
        printf("\nParking Full! No empty spot available.");
    }

    printf("\n\nUpdated Parking Layout:\n");

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            printf("%d ", parking[i][j]);
        }
        printf("\n");
    }

    return 0;
}
