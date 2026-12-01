
#include <stdio.h>

struct Book {
    int bookId, totalCopies, availableCopies;
    char title[50], author[50];
};

int main() {
    struct Book books[50];

    int bookCount = 0, choice, searchId, found;

    while(1) {
        printf("\n1.Add 2.Search 3.Issue 4.Return 5.Display Unavailable 6.Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if(choice == 6)
            break;

        if(choice == 1) {
            printf("Enter ID, Title, Author, Total Copies: ");

            scanf("%d %s %s %d",
                  &books[bookCount].bookId,
                  books[bookCount].title,
                  books[bookCount].author,
                  &books[bookCount].totalCopies);

            books[bookCount].availableCopies = books[bookCount].totalCopies;
            bookCount++;

        } else if(choice == 2) {

            printf("Enter Book ID: ");
            scanf("%d", &searchId);

            found = 0;

            for(int i = 0; i < bookCount; i++) {
                if(books[i].bookId == searchId) {

                    printf("Found: %s | Available: %d/%d\n",
                           books[i].title,
                           books[i].availableCopies,
                           books[i].totalCopies);

                    found = 1;
                    break;
                }
            }

            if(!found)
                printf("Book not found.\n");

        } else if(choice == 3) {

            printf("Enter Book ID: ");
            scanf("%d", &searchId);

            for(int i = 0; i < bookCount; i++) {
                if(books[i].bookId == searchId &&
                   books[i].availableCopies > 0) {

                    books[i].availableCopies--;
                    printf("Book issued!\n");
                }
            }

        } else if(choice == 4) {

            printf("Enter Book ID: ");
            scanf("%d", &searchId);

            for(int i = 0; i < bookCount; i++) {
                if(books[i].bookId == searchId &&
                   books[i].availableCopies < books[i].totalCopies) {

                    books[i].availableCopies++;
                    printf("Book returned!\n");
                }
            }

        } else if(choice == 5) {

            printf("Unavailable Books:\n");

            for(int i = 0; i < bookCount; i++) {
                if(books[i].availableCopies == 0) {

                    printf("ID: %d | Title: %s\n",
                           books[i].bookId, books[i].title);
                }
            }
        }
    }

    return 0;
}
