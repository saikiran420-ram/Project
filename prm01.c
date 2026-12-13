#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct {
 int book_id;
 char title[100];
 char author[100];
 float price;
 char availability_status[15];
} Book;
Book* create(int *n);
void display(Book *books, int n);
void search(Book *books, int n);
void issueBook(Book *books, int n);
void returnBook(Book *books, int n);
int main() {
 Book *books = NULL;
 int n = 0;
 int choice;
 while (1) {
 printf("\n================ LIBRARY MENU ================\n");
 printf("1. Add Book Records\n");
 printf("2. Display all Book Records\n");
 printf("3. Search Book by Book ID\n");
 printf("4. Issue a Book\n");
 printf("5. Return a Book\n");
 printf("6. Exit\n");
 printf("Enter your choice (1-6): ");
 if (scanf("%d", &choice) != 1) {
 printf("Invalid input! Exiting program.\n");
 break;
 }
 switch (choice) {
 case 1:
 if (books != NULL) {
 free(books);
 books = NULL;
 }
 books = create(&n);
 break;
 case 2: display(books, n);
 break;
 case 3: search(books, n);
 break;
 case 4: issueBook(books, n);
 break;
 case 5: returnBook(books, n);
 break;
 case 6: if (books != NULL) {
 free(books);
 }
 printf("Exiting program. Goodbye!\n");
 return 0;
 default:
 printf("Invalid choice! Please select between 1 and 6.\n");
 }
 }
 if (books != NULL) {
 free(books);
 }
 return 0;
}
Book* create(int *n) {
 printf("Enter the number of books (N): ");
 scanf("%d", n);
 if (*n <= 0) {
 printf("Invalid count. Setting book count to 0.\n");
 *n = 0;
 return NULL;
 }
 Book *books = (Book *)malloc((*n) * sizeof(Book));
 if (books == NULL) {
 printf("Memory allocation failed!\n");
 *n = 0;
 return NULL;
 }
 for (int i = 0; i < *n; i++) {
 printf("\n--- Enter Details for Book %d ---\n", i + 1);
 printf("Book ID: ");
 scanf("%d", &books[i].book_id);
 printf("Title: ");
 scanf(" %[^\n]", books[i].title);
 printf("Author: ");
 scanf(" %[^\n]", books[i].author);
 printf("Price: ");
 scanf("%f", &books[i].price);
 strcpy(books[i].availability_status, "Available");
 }
 printf("\nSuccessfully added %d book record(s).\n", *n);
 return books;
}
void display(Book *books, int n) {
 if (books == NULL || n == 0) {
 printf("\nNo book records found! Please add books first.\n");
 return;
 }
 printf("\n%-10s %-25s %-20s %-10s %-15s\n", "Book ID", "Title", "Author", "Price",
"Status");
 printf("--------------------------------------------------------------------------------\n");
 for (int i = 0; i < n; i++) {
 printf("%-10d %-25s %-20s %-10.2f %-15s\n",
 books[i].book_id,
 books[i].title,
 books[i].author,
 books[i].price,
 books[i].availability_status);
 }
}
void search(Book *books, int n) {
 if (books == NULL || n == 0) {
 printf("\nNo books available to search.\n");
 return;
 }
 int id, found = 0;
 printf("Enter Book ID to search: ");
 scanf("%d", &id);
 for (int i = 0; i < n; i++) {
 if (books[i].book_id == id) {
 printf("\nBook Found!\n");
 printf("ID: %d\n", books[i].book_id);
 printf("Title: %s\n", books[i].title);
 printf("Author: %s\n", books[i].author);
 printf("Price: %.2f\n", books[i].price);
 printf("Status: %s\n", books[i].availability_status);
 found = 1;
 break;
 }
 }
 if (!found) {
 printf("\nBook with ID %d not found.\n", id);
 }
}
void issueBook(Book *books, int n) {
 if (books == NULL || n == 0) {
 printf("\nNo books available to issue.\n");
 return;
 }
 int id, found = 0;
 printf("Enter Book ID to issue: ");
 scanf("%d", &id);
 for (int i = 0; i < n; i++) {
 if (books[i].book_id == id) {
 found = 1;
 if (strcmp(books[i].availability_status, "Available") == 0) {
 strcpy(books[i].availability_status, "Issued");
 printf("\nSuccess: Book '%s' (ID: %d) has been issued.\n", books[i].title,
books[i].book_id);
 } else {
 printf("\nNotice: Book '%s' (ID: %d) is already issued.\n", books[i].title,
books[i].book_id);
 }
 break;
 }
 }
 if (!found) {
 printf("\nBook with ID %d not found.\n", id);
 }
}
void returnBook(Book *books, int n) {
 if (books == NULL || n == 0) {
 printf("\nNo books to return.\n");
 return;
 }
 int id, found = 0;
 printf("Enter Book ID to return: ");
 scanf("%d", &id);
 for (int i = 0; i < n; i++) {
 if (books[i].book_id == id) {
 found = 1;
 if (strcmp(books[i].availability_status, "Issued") == 0) {
 strcpy(books[i].availability_status, "Available");
 printf("\nSuccess: Book '%s' (ID: %d) has been returned and is now available.\n",
books[i].title, books[i].book_id);
 } else {
 printf("\nNotice: Book '%s' (ID: %d) was not issued (currently marked Available).\n", books[i].title, books[i].book_id);
 }
 break;
 }
 }
 if (!found) {
 printf("\nBook with ID %d not found.\n", id);
 }
}