#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACTIVITIES 100
#define MAX_ROOMS 20
#define DAYS 5
#define SLOTS 5
#define NAME_LEN 80

typedef struct {
    int id;
    char course[NAME_LEN];
    char faculty[NAME_LEN];
    char batch[NAME_LEN];
    int students;
} Activity;

typedef struct {
    int id;
    char name[NAME_LEN];
    int capacity;
} Room;

typedef struct {
    int activityIndex;
    int day;
    int slot;
    int roomIndex;
} Allocation;

char *dayNames[DAYS] = {
    "Monday", "Tuesday", "Wednesday", "Thursday", "Friday"
};

char *slotNames[SLOTS] = {
    "09:00-10:00", "10:00-11:00", "11:15-12:15",
    "12:15-13:15", "14:00-15:00"
};

Activity activities[MAX_ACTIVITIES];
Room rooms[MAX_ROOMS];
Allocation schedule[MAX_ACTIVITIES];

int activityCount = 0;
int roomCount = 0;
int scheduleCount = 0;
int hasSchedule = 0;

void clearSchedule(void)
{
    scheduleCount = 0;
    hasSchedule = 0;
}

void addActivity(int id, char *course, char *faculty,
                 char *batch, int students)
{
    if (activityCount >= MAX_ACTIVITIES)
        return;

    activities[activityCount].id = id;
    strcpy(activities[activityCount].course, course);
    strcpy(activities[activityCount].faculty, faculty);
    strcpy(activities[activityCount].batch, batch);
    activities[activityCount].students = students;
    activityCount++;
}

void loadSampleData(void)
{
    activityCount = 0;
    roomCount = 0;
    clearSchedule();

    addActivity(101, "Programming in C","Prof. Deepanshu Satyawaliya","CSE-A",48);
    addActivity(102, "Mathematics-II","Prof. Reshu gupta", "CSE-A",48);
    addActivity(103, "Digital Electronics","prof. Kulluri Shareef", "CSE-A", 48);
    addActivity(104, "Data Structures", "Prof.Vivek Kumar", "CSE-B", 42);
    addActivity(105, "DAA","Prof. Sandeep Kumain", "CSE-B", 42);
    addActivity(106, "AML", "Prof.Juhi Agarwal", "CSE-B", 42);
    addActivity(107, "COA","Prof.Sonal Talreja", "CSE-A", 55);
    addActivity(108, "Operating System", "Prof.Goutam Dutta", "CSE-A", 55);
    addActivity(109, "DCN", "Prof. Anish Vishwakarma", "CSE-A", 48);
    addActivity(110, "Physics", "Prof. Parshwjit Kalita", "CSE-B", 42);

    rooms[0].id = 1;
    strcpy(rooms[0].name, "Room 101");
    rooms[0].capacity = 60;

    rooms[1].id = 2;
    strcpy(rooms[1].name, "Room 102");
    rooms[1].capacity = 50;

    rooms[2].id = 3;
    strcpy(rooms[2].name, "Room 201");
    rooms[2].capacity = 45;

    rooms[3].id = 4;
    strcpy(rooms[3].name, "Room 202");
    rooms[3].capacity = 40;

    roomCount = 4;
}

int sameText(char *a, char *b)
{
    return strcmp(a, b) == 0;
}

int isFree(int activityIndex, int day, int slot, int roomIndex)
{
    int i;

    for (i = 0; i < scheduleCount; i++) {
        if (schedule[i].day == day && schedule[i].slot == slot) {
            if (schedule[i].roomIndex == roomIndex)
                return 0;

            if (sameText(activities[schedule[i].activityIndex].faculty,
                         activities[activityIndex].faculty))
                return 0;

            if (sameText(activities[schedule[i].activityIndex].batch,
                         activities[activityIndex].batch))
                return 0;
        }
    }
    return 1;
}

void printSchedule(void)
{
    int i;
    int index;

    if (!hasSchedule || scheduleCount == 0) {
        printf("\nNo timetable has been generated yet. Choose option 3 or 4.\n");
        return;
    }

    printf("\n%-10s %-15s %-22s %-18s %-10s %-10s\n",
           "Day", "Time", "Course", "Faculty", "Batch", "Room");

    printf("-----------------------------------------------------------------------------------------------\n");

    for (i = 0; i < scheduleCount; i++) {
        index = schedule[i].activityIndex;

        printf("%-10s %-15s %-22s %-18s %-10s %-10s\n",
               dayNames[schedule[i].day],
               slotNames[schedule[i].slot],
               activities[index].course,
               activities[index].faculty,
               activities[index].batch,
               rooms[schedule[i].roomIndex].name);
    }

    printf("\nScheduled activities: %d / %d\n", scheduleCount, activityCount);

    if (scheduleCount < activityCount)
        printf("Unscheduled activities: %d\n", activityCount - scheduleCount);
}

void showActivities(void)
{
    int i;

    printf("\nACTIVITY DATA\n");
    printf("%-6s %-24s %-18s %-10s %-8s\n",
           "ID", "Course", "Faculty", "Batch", "Students");

    printf("--------------------------------------------------------------------------\n");

    for (i = 0; i < activityCount; i++) {
        printf("%-6d %-24s %-18s %-10s %-8d\n",
               activities[i].id,
               activities[i].course,
               activities[i].faculty,
               activities[i].batch,
               activities[i].students);
    }

    printf("\nROOM DATA\n");

    for (i = 0; i < roomCount; i++)
        printf("%d. %s (capacity: %d)\n",
               rooms[i].id, rooms[i].name, rooms[i].capacity);
}

void makeOrder(int order[])
{
    int i, j, key;

    for (i = 0; i < activityCount; i++)
        order[i] = i;

    for (i = 1; i < activityCount; i++) {
        key = order[i];
        j = i - 1;

        while (j >= 0 &&
               activities[order[j]].students < activities[key].students) {
            order[j + 1] = order[j];
            j--;
        }

        order[j + 1] = key;
    }
}

int greedyGenerate(void)
{
    int order[MAX_ACTIVITIES];
    int k, d, s, r, placed;
    int idx;

    clearSchedule();
    makeOrder(order);

    for (k = 0; k < activityCount; k++) {
        idx = order[k];
        placed = 0;

        for (d = 0; d < DAYS && !placed; d++) {
            for (s = 0; s < SLOTS && !placed; s++) {
                for (r = 0; r < roomCount && !placed; r++) {
                    if (rooms[r].capacity >= activities[idx].students &&
                        isFree(idx, d, s, r)) {

                        schedule[scheduleCount].activityIndex = idx;
                        schedule[scheduleCount].day = d;
                        schedule[scheduleCount].slot = s;
                        schedule[scheduleCount].roomIndex = r;

                        scheduleCount++;
                        placed = 1;
                    }
                }
            }
        }
    }

    hasSchedule = 1;
    return scheduleCount;
}

int backtrack(int order[], int position)
{
    int d, s, r, idx;

    if (position == activityCount)
        return 1;

    idx = order[position];

    for (d = 0; d < DAYS; d++) {
        for (s = 0; s < SLOTS; s++) {
            for (r = 0; r < roomCount; r++) {

                if (rooms[r].capacity >= activities[idx].students &&
                    isFree(idx, d, s, r)) {

                    schedule[scheduleCount].activityIndex = idx;
                    schedule[scheduleCount].day = d;
                    schedule[scheduleCount].slot = s;
                    schedule[scheduleCount].roomIndex = r;

                    scheduleCount++;

                    if (backtrack(order, position + 1))
                        return 1;

                    scheduleCount--;
                }
            }
        }
    }

    return 0;
}

void runBacktracking(void)
{
    int order[MAX_ACTIVITIES];
    int success;

    clearSchedule();
    makeOrder(order);

    success = backtrack(order, 0);
    hasSchedule = 1;

    if (success) {
        printf("\nBacktracking found a complete valid timetable.\n");
    } else {
        printf("\nA complete timetable was not found for this dataset.\n");
        clearSchedule();
    }
}

void searchCourse(void)
{
    char key[NAME_LEN];
    int i, found = 0;

    printf("Enter exact course name: ");
    scanf(" %79[^\n]", key);

    for (i = 0; i < activityCount; i++) {
        if (sameText(activities[i].course, key)) {
            printf("Found: ID %d | Faculty: %s | Batch: %s | Students: %d\n",
                   activities[i].id,
                   activities[i].faculty,
                   activities[i].batch,
                   activities[i].students);
            found = 1;
        }
    }

    if (!found)
        printf("No matching course found.\n");
}

void exportCSV(void)
{
    FILE *fp;
    int i, index;
    int roomIndex;

    if (!hasSchedule || scheduleCount == 0) {
        printf("Generate a timetable before exporting.\n");
        return;
    }

    fp = fopen("timetable.csv", "w");

    if (fp == NULL) {
        printf("Could not create timetable.csv\n");
        return;
    }

    fprintf(fp, "Day,Time,Course,Faculty,Batch,Students,Room,RoomCapacity\n");

    for (i = 0; i < scheduleCount; i++) {
        index = schedule[i].activityIndex;
        roomIndex = schedule[i].roomIndex;

        fprintf(fp, "%s,%s,\"%s\",\"%s\",%s,%d,%s,%d\n",
                dayNames[schedule[i].day],
                slotNames[schedule[i].slot],
                activities[index].course,
                activities[index].faculty,
                activities[index].batch,
                activities[index].students,
                rooms[roomIndex].name,
                rooms[roomIndex].capacity);
    }

    fclose(fp);
    printf("Timetable exported successfully to timetable.csv\n");
}

void showMenu(void)
{
    printf("\n========== UNIVERSITY TIMETABLE ENGINE ==========\n");
    printf("1. Load sample university data\n");
    printf("2. Display activities and classrooms\n");
    printf("3. Generate timetable using Greedy algorithm\n");
    printf("4. Generate timetable using Backtracking\n");
    printf("5. Display generated timetable\n");
    printf("6. Search course by exact name\n");
    printf("7. Export timetable to CSV\n");
    printf("0. Exit\n");
    printf("Enter your choice: ");
}

int main(void)
{
    int choice;
    int ch;
    int count;

    loadSampleData();

    printf("University Timetable and Classroom Allocation Engine\n");
    printf("Sample data loaded. Select an option from the menu.\n");

    do {
        showMenu();

        if (scanf("%d", &choice) != 1) {
            while ((ch = getchar()) != '\n' && ch != EOF)
                ;
            printf("Invalid input. Please enter a menu number.\n");
            choice = -1;
            continue;
        }

        switch (choice) {
            case 1:
                loadSampleData();
                printf("Sample data loaded successfully.\n");
                break;

            case 2:
                showActivities();
                break;

            case 3:
                count = greedyGenerate();
                printf("\nGreedy algorithm scheduled %d out of %d activities.\n",
                       count, activityCount);
                printSchedule();
                break;

            case 4:
                runBacktracking();
                printSchedule();
                break;

            case 5:
                printSchedule();
                break;

            case 6:
                searchCourse();
                break;

            case 7:
                exportCSV();
                break;

            case 0:
                printf("Program closed.\n");
                break;

            default:
                printf("Invalid choice. Please select 0 to 7.\n");
        }

    } while (choice != 0);

    return 0;
}
