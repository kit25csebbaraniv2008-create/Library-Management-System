#include <stdio.h>

struct Book {
    char title[50];
    char author[50];
    int available;          
    char issuedTo[50];      
};

int main() {
    struct Book b;
    int choice;

    
    printf("Enter Book Title: ");
    
    scanf(" %49[^\n]", b.title);

    printf("Enter Book Author: ");
    
    scanf(" %49[^\n]", b.author);

    b.available = 1;        
    b.issuedTo[0] = '\0';   

    while (1) {
        printf("\n----- Library Menu -----\n");
        printf("1. Show Book Details\n");
        printf("2. Issue Book\n");
        printf("3. Return Book\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            
            case 1:
                printf("\nBook Title : %s", b.title);
                printf("\nAuthor     : %s", b.author);

                if (b.available)
                    printf("\nStatus     : Available\n");
                else
                    printf("\nStatus     : Issued\nIssued To  : %s\n", b.issuedTo);
                break;

            case 2:
                if (b.available == 1) {
                    printf("\nEnter name of person issuing the book: ");
                
                    scanf(" %49[^\n]", b.issuedTo);

                    b.available = 0;
                    printf("\nBook issued to %s\n", b.issuedTo);
                } else {
                    printf("\nBook already issued to %s\n", b.issuedTo);
                }
                break;

            case 3:
                if (b.available == 0) {
                    printf("\nBook returned from %s\n", b.issuedTo);

                    b.available = 1;
                    b.issuedTo[0] = '\0'; 
                } else {
                    printf("\nBook is already in library.\n");
                }
                break;

            case 4:
                printf("\nExiting program...\n");
                return 0;

            default:
                printf("\nInvalid choice! Try again.\n");
        }
    }
}
