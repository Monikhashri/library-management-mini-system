#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_ISSUES 200

struct Book {
    int id;
    char title[50];
    char author[50];
    int totalCopies;
    int availableCopies;
};

struct Issue {
    int studentId;
    char studentName[50];
    int bookId;
    int status; /* 1 = Issued, 0 = Returned */
};

struct Book books[MAX_BOOKS];
struct Issue issues[MAX_ISSUES];
int bookCount = 0;
int issueCount = 0;

int findBook(int id);
void clearInputBuffer(void);
void readLine(char text[], int size);
void addBook(void);
void displayBooks(void);
void searchBook(void);
void issueBook(void);
void returnBook(void);
void displayIssuedBooks(void);

int main(void) {
    int choice;

    printf("=====================================\n");
    printf("       LIBRARY MANAGEMENT SYSTEM\n");
    printf("=====================================\n");
    printf("1. Add Book\n");
    printf("2. Display Books\n");
    printf("3. Search Book\n");
    printf("4. Issue Book\n");
    printf("5. Return Book\n");
    printf("6. Display Issued Books\n");
    printf("7. Exit\n");

    while (1) {
        printf("\nEnter Choice (1-7): ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Program ended.\n");
            break;
        }
        clearInputBuffer();

        switch (choice) {
            case 1:
                addBook();
                break;
            case 2:
                displayBooks();
                break;
            case 3:
                searchBook();
                break;
            case 4:
                issueBook();
                break;
            case 5:
                returnBook();
                break;
            case 6:
                displayIssuedBooks();
                break;
            case 7:
                printf("\nThank you for using the Library Management System.\n");
                return 0;
            default:
                printf("Invalid choice. Please enter a number from 1 to 7.\n");
        }
    }

    return 0;
}

int findBook(int id) {
    int i;

    for (i = 0; i < bookCount; i++) {
        if (books[i].id == id) {
            return i;
        }
    }

    return -1;
}

void clearInputBuffer(void) {
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* Clear the remaining characters in the input line. */
    }
}

void readLine(char text[], int size) {
    if (fgets(text, size, stdin) != NULL) {
        text[strcspn(text, "\n")] = '\0';
    } else {
        text[0] = '\0';
    }
}

void addBook(void) {
    int id;

    if (bookCount >= MAX_BOOKS) {
        printf("Book storage is full. Cannot add more books.\n");
        return;
    }

    printf("\nEnter Book ID: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid Book ID.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    if (findBook(id) != -1) {
        printf("A book with this ID already exists.\n");
        return;
    }

    books[bookCount].id = id;

    printf("Enter Book Title: ");
    readLine(books[bookCount].title, sizeof(books[bookCount].title));

    printf("Enter Author Name: ");
    readLine(books[bookCount].author, sizeof(books[bookCount].author));

    printf("Enter Total Copies: ");
    if (scanf("%d", &books[bookCount].totalCopies) != 1) {
        printf("Invalid number of copies. Book was not added.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    if (books[bookCount].totalCopies <= 0) {
        printf("Total copies must be greater than zero. Book was not added.\n");
        return;
    }

    books[bookCount].availableCopies = books[bookCount].totalCopies;
    bookCount++;

    printf("\nBook added successfully.\n");
}

void displayBooks(void) {
    int i;

    if (bookCount == 0) {
        printf("\nNo books are available in the library.\n");
        return;
    }

    printf("\n----------- BOOK DETAILS -----------\n");

    for (i = 0; i < bookCount; i++) {
        printf("\nBook ID: %d\n", books[i].id);
        printf("Title: %s\n", books[i].title);
        printf("Author: %s\n", books[i].author);
        printf("Total Copies: %d\n", books[i].totalCopies);
        printf("Available Copies: %d\n", books[i].availableCopies);

        if (books[i].availableCopies > 0) {
            printf("Status: Available\n");
        } else {
            printf("Status: Not Available\n");
        }
    }
}

void searchBook(void) {
    int id;
    int index;

    printf("\nEnter Book ID to Search: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid Book ID.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    index = findBook(id);

    if (index == -1) {
        printf("Book not found.\n");
    } else {
        printf("\nBook Found\n");
        printf("Book ID: %d\n", books[index].id);
        printf("Title: %s\n", books[index].title);
        printf("Author: %s\n", books[index].author);
        printf("Total Copies: %d\n", books[index].totalCopies);
        printf("Available Copies: %d\n", books[index].availableCopies);
    }
}

void issueBook(void) {
    int bookId;
    int index;

    if (issueCount >= MAX_ISSUES) {
        printf("Issue record storage is full.\n");
        return;
    }

    printf("\nEnter Student ID: ");
    if (scanf("%d", &issues[issueCount].studentId) != 1) {
        printf("Invalid Student ID.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    printf("Enter Student Name: ");
    readLine(issues[issueCount].studentName, sizeof(issues[issueCount].studentName));

    printf("Enter Book ID to Issue: ");
    if (scanf("%d", &bookId) != 1) {
        printf("Invalid Book ID.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    index = findBook(bookId);

    if (index == -1) {
        printf("Book not found.\n");
        return;
    }

    if (books[index].availableCopies <= 0) {
        printf("No copies of this book are currently available.\n");
        return;
    }

    issues[issueCount].bookId = bookId;
    issues[issueCount].status = 1;
    books[index].availableCopies--;
    issueCount++;

    printf("\nBook issued successfully.\n");
    printf("Student ID: %d\n", issues[issueCount - 1].studentId);
    printf("Student Name: %s\n", issues[issueCount - 1].studentName);
    printf("Book ID: %d\n", bookId);
    printf("Book Title: %s\n", books[index].title);
    printf("Available Copies: %d\n", books[index].availableCopies);
}

void returnBook(void) {
    int studentId;
    int bookId;
    int i;
    int index;

    printf("\nEnter Student ID: ");
    if (scanf("%d", &studentId) != 1) {
        printf("Invalid Student ID.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    printf("Enter Book ID to Return: ");
    if (scanf("%d", &bookId) != 1) {
        printf("Invalid Book ID.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    for (i = 0; i < issueCount; i++) {
        if (issues[i].studentId == studentId &&
            issues[i].bookId == bookId &&
            issues[i].status == 1) {

            index = findBook(bookId);

            if (index != -1) {
                issues[i].status = 0;
                books[index].availableCopies++;

                printf("\nBook returned successfully.\n");
                printf("Student ID: %d\n", issues[i].studentId);
                printf("Student Name: %s\n", issues[i].studentName);
                printf("Book ID: %d\n", bookId);
                printf("Book Title: %s\n", books[index].title);
                printf("Available Copies: %d\n", books[index].availableCopies);
                return;
            }
        }
    }

    printf("No matching active issue record was found.\n");
}

void displayIssuedBooks(void) {
    int i;
    int found = 0;

    printf("\n-------- CURRENTLY ISSUED BOOKS --------\n");

    for (i = 0; i < issueCount; i++) {
        if (issues[i].status == 1) {
            int index = findBook(issues[i].bookId);

            printf("\nStudent ID: %d\n", issues[i].studentId);
            printf("Student Name: %s\n", issues[i].studentName);
            printf("Book ID: %d\n", issues[i].bookId);

            if (index != -1) {
                printf("Book Title: %s\n", books[index].title);
            }

            found = 1;
        }
    }

    if (found == 0) {
        printf("No books are currently issued.\n");
    }
}
