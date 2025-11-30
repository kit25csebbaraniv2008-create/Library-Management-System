#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX 100

typedef struct {
    int id;
    char title[50];
    char author[50];
    int available;
    char issuedTime[50];
    char issuedToName[50];
    char issuedToDept[50];
    char issuedToReg[20];
} Book;

Book books[MAX];
int bookCount = 0;
int nextBookID = 1001;

void getTimeNow(char *buff) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(buff, 50, "%d-%m-%Y %H:%M:%S", t);
}

void saveData() {
    FILE *fb = fopen("books.dat", "wb");
    if (!fb) {
        printf("Error saving data!\n");
        return;
    }
    fwrite(&bookCount, sizeof(int), 1, fb);
    fwrite(books, sizeof(Book), bookCount, fb);
    fwrite(&nextBookID, sizeof(int), 1, fb);
    fclose(fb);
}

void loadData() {
    FILE *fb = fopen("books.dat", "rb");
    if (!fb) return;

    if (fread(&bookCount, sizeof(int), 1, fb) != 1) {
        fclose(fb);
        return;
    }

    if (bookCount < 0 || bookCount > MAX) {
        bookCount = 0;
        fclose(fb);
        return;
    }

    fread(books, sizeof(Book), bookCount, fb);
    fread(&nextBookID, sizeof(int), 1, fb);
    fclose(fb);
}

int findBook(int id) {
    for (int i = 0; i < bookCount; i++)
        if (books[i].id == id) return i;
    return -1;
}

void logBook() {
    if (bookCount >= MAX) {
        printf("Error: Maximum book limit reached!\n");
        return;
    }

    Book *bk = &books[bookCount];

    printf("Enter book title : ");
    scanf(" %49[^\n]", bk->title);

    printf("Enter author name : ");
    scanf(" %49[^\n]", bk->author);

    bk->id = nextBookID++;
    bk->available = 1;

    strcpy(bk->issuedTime, "Not Issued");
    strcpy(bk->issuedToName, "-");
    strcpy(bk->issuedToDept, "-");
    strcpy(bk->issuedToReg, "-");

    bookCount++;

    printf("Book Logged Successfully! Book ID = %d\n", bk->id);

    saveData();
}

void issueBook() {
    int bid;

    printf("Enter Book ID: ");
    if (scanf("%d", &bid) != 1) {
        printf("Invalid input! Only numbers allowed.\n");
        while (getchar() != '\n');
        return;
    }

    int i = findBook(bid);
    if (i == -1) {
        printf("Book not found!\n");
        return;
    }
    if (!books[i].available) {
        printf("Book already issued!\n");
        return;
    }

    printf("Enter Student Name: ");
    scanf(" %49[^\n]", books[i].issuedToName);

    printf("Enter Department: ");
    scanf(" %49[^\n]", books[i].issuedToDept);

    printf("Enter Register Number: ");
    scanf(" %19[^\n]", books[i].issuedToReg);

    getTimeNow(books[i].issuedTime);
    books[i].available = 0;

    printf("Book issued successfully on %s\n", books[i].issuedTime);

    saveData();
}

void returnBook() {
    int bid;

    printf("Enter Book ID: ");
    if (scanf("%d", &bid) != 1) {
        printf("Invalid input! Only numbers allowed.\n");
        while (getchar() != '\n');
        return;
    }

    int i = findBook(bid);
    if (i == -1) {
        printf("Book not found!\n");
        return;
    }
    if (books[i].available) {
        printf("Book is not issued!\n");
        return;
    }

    books[i].available = 1;
    strcpy(books[i].issuedTime, "Not Issued");
    strcpy(books[i].issuedToName, "-");
    strcpy(books[i].issuedToDept, "-");
    strcpy(books[i].issuedToReg, "-");

    printf("Book returned successfully!\n");

    saveData();
}

void viewAllBooks() {
    if (bookCount == 0) {
        printf("No books available.\n");
        return;
    }

    printf("\n------ ALL LOGGED BOOKS (Total %d) ------\n", bookCount);
    for (int i = 0; i < bookCount; i++) {
        printf("\nID: %d\nTitle: %s\nAuthor: %s\nStatus: %s\n",
            books[i].id,
            books[i].title,
            books[i].author,
            books[i].available ? "Available" : "Issued");
    }
}

void viewIssuedBooks() {
    int found = 0;
    printf("\n------ ISSUED BOOKS ------\n");

    for (int i = 0; i < bookCount; i++) {
        if (!books[i].available) {
            found = 1;
            printf("\nBook ID: %d\nTitle: %s\nIssued To: %s (%s, %s)\nIssued Time: %s\n",
                books[i].id, books[i].title,
                books[i].issuedToName,
                books[i].issuedToDept,
                books[i].issuedToReg,
                books[i].issuedTime
            );
        }
    }

    if (!found) printf("No books are issued.\n");
}

void checkAvailability() {
    int bid;

    printf("Enter Book ID: ");
    if (scanf("%d", &bid) != 1) {
        printf("Invalid input! Only numbers allowed.\n");
        while (getchar() != '\n');
        return;
    }

    int i = findBook(bid);
    if (i == -1) {
        printf("Book not found!\n");
        return;
    }

    if (books[i].available)
        printf("Book is AVAILABLE\n");
    else
        printf("Book is NOT AVAILABLE (Issued to %s, Reg: %s)\n",
               books[i].issuedToName, books[i].issuedToReg);
}

int main() {
    loadData();

    int ch;
    while (1) {
        printf("\n===== LIBRARY MENU =====\n");
        printf("1. Log Book\n");
        printf("2. View All Books\n");
        printf("3. Issue Book\n");
        printf("4. Return Book\n");
        printf("5. Check Availability\n");
        printf("6. Issued Books List\n");
        printf("7. Exit\n");
        printf("Choice: ");

        if (scanf("%d", &ch) != 1) {
            printf("Invalid choice! Only numbers allowed.\n");
            while (getchar() != '\n');
            continue;
        }

        switch (ch) {
            case 1: logBook(); break;
            case 2: viewAllBooks(); break;
            case 3: issueBook(); break;
            case 4: returnBook(); break;
            case 5: checkAvailability(); break;
            case 6: viewIssuedBooks(); break;
            case 7: printf("Exiting...\n"); return 0;
            default: printf("Invalid choice!\n");
        }
    }
}
