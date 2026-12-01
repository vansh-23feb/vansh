
#include <stdio.h>

struct Student {
    int rollNumber;
    char name[50];
    int marks[5];
    int totalMarks;
    float percentage;
};

int main() {
    int studentCount;

    printf("Enter number of students: ");
    scanf("%d", &studentCount);

    struct Student students[studentCount];

    float classTotal = 0;
    int topperIndex = 0;

    for(int i = 0; i < studentCount; i++) {

        printf("\nEnter Roll and Name: ");
        scanf("%d %s", &students[i].rollNumber, students[i].name);

        students[i].totalMarks = 0;

        printf("Enter 5 subject marks: ");

        for(int j = 0; j < 5; j++) {
            scanf("%d", &students[i].marks[j]);
            students[i].totalMarks += students[i].marks[j];
        }

        students[i].percentage = students[i].totalMarks / 5.0;

        classTotal += students[i].totalMarks;

        if(students[i].totalMarks > students[topperIndex].totalMarks)
            topperIndex = i;
    }

    printf("\n--- Class Topper ---\n");

    printf("%s (Roll: %d) | Total: %d | Percentage: %.2f%%\n",
           students[topperIndex].name,
           students[topperIndex].rollNumber,
           students[topperIndex].totalMarks,
           students[topperIndex].percentage);

    printf("\n--- Students Failed in 1 or More Subjects ---\n");

    for(int i = 0; i < studentCount; i++) {
        int failed = 0;

        for(int j = 0; j < 5; j++) {
            if(students[i].marks[j] < 40)
                failed = 1;
        }

        if(failed)
            printf("%s (Roll: %d)\n",
                   students[i].name, students[i].rollNumber);
    }

    printf("\nClass Average Marks: %.2f\n",
           classTotal / (studentCount * 5.0));

    return 0;
}
