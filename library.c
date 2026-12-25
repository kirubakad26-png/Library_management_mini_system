#include <stdio.h>

#define MAX 100

struct Book {
    int id;
    char title[50];
    char author[50];
    int issued;              /* 0 = available, 1 = issued */
};

struct Book books[MAX];      /* array of structures */
int count = 0;               /* number of books stored */

/* returns the position of the book, or -1 if not found */
int findBook(int id)
{
    for (int i = 0; i < count; i++)
        if (books[i].id == id)
            return i;
    return -1;
}

void addBook(void)
{
    struct Book b;

    if (count == MAX) {
        printf("Library is full.\n");
        return;
    }
    printf("Book ID: ");
    if (scanf("%d", &b.id) != 1 || findBook(b.id) != -1) {
        printf("Invalid or duplicate ID.\n");
        scanf("%*[^\n]");    /* throw away bad input */
        return;
    }
    printf("Title: ");
    scanf(" %49[^\n]", b.title);
    printf("Author: ");
    scanf(" %49[^\n]", b.author);
    b.issued = 0;
    books[count++] = b;
    printf("Book added.\n");
}

/* prints one book in a single line */
void printBook(const struct Book *b)
{
    printf("%d | %s | %s | %s\n", b->id, b->title, b->author,
           b->issued ? "Issued" : "Available");
}

/* asks for an ID and returns the position of that book, or -1 */
int askBook(void)
{
    int id, pos;

    printf("Book ID: ");
    if (scanf("%d", &id) != 1) {
        scanf("%*[^\n]");
        printf("Invalid ID.\n");
        return -1;
    }
    pos = findBook(id);
    if (pos == -1)
        printf("Book not found.\n");
    return pos;
}

void searchBook(void)
{
    int pos = askBook();
    if (pos != -1)
        printBook(&books[pos]);
}

/* status 1 issues the book, status 0 returns it */
void changeStatus(int status)
{
    int pos = askBook();

    if (pos == -1)
        return;
    if (books[pos].issued == status) {
        printf(status ? "Book is already issued.\n" : "Book was not issued.\n");
        return;
    }
    books[pos].issued = status;
    printf(status ? "Book issued.\n" : "Book returned.\n");
}

void displayBooks(void)
{
    if (count == 0) {
        printf("No books yet.\n");
        return;
    }
    for (int i = 0; i < count; i++)
        printBook(&books[i]);
}

int main(void)
{
    int choice;
    do {
        printf("\n1.Add 2.Display 3.Search 4.Issue 5.Return 6.Exit\nChoice: ");
        if (scanf("%d", &choice) != 1)
            break;
        switch (choice) {
        case 1: addBook(); break;
        case 2: displayBooks(); break;
        case 3: searchBook(); break;
        case 4: changeStatus(1); break;
        case 5: changeStatus(0); break;
        case 6: printf("Thank you.\n"); break;
        default: printf("Invalid choice.\n");
        }
    } while (choice != 6);
    return 0;
}


