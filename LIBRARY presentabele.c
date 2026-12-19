

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

union Rack {
    int number;
    char code[8];
};

struct Book {
    int id;
    char category[20];
    char name[50];
    char author[40];
    int qty;
    float price;
    int rackType;
    union Rack rack;
};

struct Book books[MAX];
int count = 0;
char password[20] = "admin";
char categories[6][20] = {"Computer", "Electronics", "Electrical",
                          "Civil", "Mechanical", "Architecture"};



void saveData() {
    FILE *fp = fopen("books.dat", "wb");
    if (fp == NULL) return;
    fwrite(&count, sizeof(int), 1, fp);
    fwrite(books, sizeof(struct Book), count, fp);
    fclose(fp);
}

void loadData() {
    FILE *fp = fopen("books.dat", "rb");
    if (fp == NULL) return;
    fread(&count, sizeof(int), 1, fp);
    fread(books, sizeof(struct Book), count, fp);
    fclose(fp);
}

void savePassword() {
    FILE *fp = fopen("password.txt", "w");
    if (fp == NULL) return;
    fprintf(fp, "%s", password);
    fclose(fp);
}

void loadPassword() {
    FILE *fp = fopen("password.txt", "r");
    if (fp == NULL) return;
    fscanf(fp, "%s", password);
    fclose(fp);
}

int findBook(int id) {
    int i;
    for (i = 0; i < count; i++) {
        if (books[i].id == id)
            return i;
    }
    return -1;
}

void showHeader() {
    printf("%-12s %-6s %-20s %-15s %-5s %-8s %-6s\n",
           "CATEGORY", "ID", "BOOK NAME", "AUTHOR", "QTY", "PRICE", "RACK");
    printf("-----------------------------------------------------------------------------\n");
}

void showBook(int i) {
    printf("%-12s %-6d %-20s %-15s %-5d %-8.2f ",
           books[i].category, books[i].id, books[i].name,
           books[i].author, books[i].qty, books[i].price);

    if (books[i].rackType == 1)
        printf("%-6d\n", books[i].rack.number);
    else
        printf("%-6s\n", books[i].rack.code);
}



void addBook() {
    struct Book b;
    int i, choice;

    if (count >= MAX) {
        printf("Library is full!\n");
        system("pause");
        return;
    }

    system("cls");
    printf("========== SELECT CATEGORY ==========\n\n");
    for (i = 0; i < 6; i++)
        printf("  %d. %s\n", i + 1, categories[i]);
    printf("  7. Back to main menu\n");
    printf("\nEnter your choice: ");
    scanf("%d", &choice);

    if (choice < 1 || choice > 6)
        return;
    strcpy(b.category, categories[choice - 1]);

    system("cls");
    printf("Enter the information below\n\n");
    printf("Category: %s\n", b.category);

    printf("Book ID: ");
    scanf("%d", &b.id);
    if (findBook(b.id) != -1) {
        printf("\nA book with this ID already exists!\n");
        system("pause");
        return;
    }

    printf("Book Name: ");
    scanf(" %[^\n]", b.name);
    printf("Author: ");
    scanf(" %[^\n]", b.author);
    printf("Quantity: ");
    scanf("%d", &b.qty);
    printf("Price: ");
    scanf("%f", &b.price);

    printf("Rack type (1 = number like 4,any other number = code like A3): ");
    scanf("%d", &b.rackType);
    if (b.rackType == 1) {
        printf("Rack No: ");
        scanf("%d", &b.rack.number);
    } else {
        b.rackType = 2;
        printf("Rack Code: ");
        scanf("%7s", b.rack.code);
    }

    books[count] = b;
    count++;
    saveData();

    printf("\nBook added successfully!\n");
    system("pause");
}

void deleteBook() {
    int id, pos, i;
    char ans;

    system("cls");
    printf("========== DELETE A BOOK ==========\n\n");
    printf("Enter Book ID to delete: ");
    scanf("%d", &id);

    pos = findBook(id);
    if (pos == -1) {
        printf("\nNo book found with this ID.\n");
        system("pause");
        return;
    }

    printf("\n");
    showHeader();
    showBook(pos);

    printf("\nReally delete this book? (y/n): ");
    scanf(" %c", &ans);

    if (ans == 'y' || ans == 'Y') {
        for (i = pos; i < count - 1; i++)
            books[i] = books[i + 1];
        count--;
        saveData();
        printf("\nBook deleted.\n");
    } else {
        printf("\nCancelled.\n");
    }
    system("pause");
}

void searchBook() {
    int choice, id, pos, i, found = 0;
    char word[50];

    system("cls");
    printf("========== SEARCH BOOK ==========\n\n");
    printf("  1. Search by Book ID\n");
    printf("  2. Search by Book Name\n");
    printf("  3. Back to main menu\n");
    printf("\nEnter your choice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        printf("Enter Book ID: ");
        scanf("%d", &id);
        pos = findBook(id);
        if (pos == -1) {
            printf("\nBook not found.\n");
        } else {
            printf("\n");
            showHeader();
            showBook(pos);
        }
    } else if (choice == 2) {
        printf("Enter book name (or part of it): ");
        scanf(" %[^\n]", word);
        printf("\n");
        showHeader();
        for (i = 0; i < count; i++) {
            if (strstr(books[i].name, word) != NULL) {
                showBook(i);
                found = 1;
            }
        }
        if (found == 0)
            printf("No matching books found.\n");
    } else {
        return;
    }
    system("pause");
}

void viewBooks() {
    int i;

    system("cls");
    printf("************ Book List ************\n\n");

    if (count == 0) {
        printf("The library is empty.\n");
    } else {
        showHeader();
        for (i = 0; i < count; i++)
            showBook(i);
        printf("\nTotal books: %d\n", count);
    }
    system("pause");
}

void editBook() {
    int id, pos, choice;
    char text[8];

    system("cls");
    printf("========== EDIT BOOK RECORD ==========\n\n");
    printf("Enter Book ID to edit: ");
    scanf("%d", &id);

    pos = findBook(id);
    if (pos == -1) {
        printf("\nNo book found with this ID.\n");
        system("pause");
        return;
    }

    printf("\n");
    showHeader();
    showBook(pos);

    printf("\n  1. Book Name\n");
    printf("  2. Author\n");
    printf("  3. Quantity\n");
    printf("  4. Price\n");
    printf("  5. Rack\n");
    printf("  6. Cancel\n");
    printf("\nWhat do you want to change? ");
    scanf("%d", &choice);

    if (choice == 1) {
        printf("New name: ");
        scanf(" %[^\n]", books[pos].name);
    } else if (choice == 2) {
        printf("New author: ");
        scanf(" %[^\n]", books[pos].author);
    } else if (choice == 3) {
        printf("New quantity: ");
        scanf("%d", &books[pos].qty);
    } else if (choice == 4) {
        printf("New price: ");
        scanf("%f", &books[pos].price);
    } else if (choice == 5) {
        printf("Rack type (1 = number, 2 = code): ");
        scanf("%d", &books[pos].rackType);
        if (books[pos].rackType == 1) {
            printf("New rack number: ");
            scanf("%d", &books[pos].rack.number);
        } else {
            books[pos].rackType = 2;
            printf("New rack code: ");
            scanf("%7s", text);
            strcpy(books[pos].rack.code, text);
        }
    } else {
        return;
    }

    saveData();
    printf("\nRecord updated!\n");
    system("pause");
}

void changePassword() {
    char old[20], new1[20], new2[20];

    system("cls");
    printf("========== CHANGE PASSWORD ==========\n\n");
    printf("Current password: ");
    scanf("%s", old);

    if (strcmp(old, password) != 0) {
        printf("\nWrong password.\n");
        system("pause");
        return;
    }

    printf("New password: ");
    scanf("%s", new1);
    printf("Confirm password: ");
    scanf("%s", new2);

    if (strcmp(new1, new2) == 0) {
        strcpy(password, new1);
        savePassword();
        printf("\nPassword changed!\n");
    } else {
        printf("\nPasswords did not match.\n");
    }
    system("pause");
}

int login() {
    char pass[20];
    int attempt;

    for (attempt = 1; attempt <= 3; attempt++) {
        system("cls");
        printf("========== LOGIN ==========\n\n");
        printf("Enter password: ");
        scanf("%s", pass);

        if (strcmp(pass, password) == 0)
            return 1;

        printf("\nWrong password (%d/3)\n", attempt);
        system("pause");
    }
    return 0;
}



int main() {
    int choice;

    loadPassword();
    loadData();

    if (login() == 0) {
        printf("\nToo many wrong attempts. Goodbye!\n");
        return 0;
    }

    do {
        system("cls");
        printf("========== MAIN MENU ==========\n\n");
        printf("  1. Add Books\n");
        printf("  2. Delete Book\n");
        printf("  3. Search Book\n");
        printf("  4. View Book List\n");
        printf("  5. Edit Book Record\n");
        printf("  6. Change Password\n");
        printf("  7. Close Application\n");
        printf("\n===============================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addBook();        break;
            case 2: deleteBook();     break;
            case 3: searchBook();     break;
            case 4: viewBooks();      break;
            case 5: editBook();       break;
            case 6: changePassword(); break;
            case 7: break;
            default:
                printf("Invalid choice, try 1-7.\n");
                system("pause");
        }
    } while (choice != 7);

    saveData();
    printf("\nThank you for using the Library System. Goodbye!\n");
    return 0;
}
