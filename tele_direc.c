#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define FILE_NAME "contacts.dat"

struct Contact {
    char name[50];
    char phone[20];
    char address[100];   
};

void addContact();
void viewContacts();
void searchContact();
void updateContact();
void deleteContact();

// Menu input
int getChoice() {
    char buffer[10];
    printf("Enter choice: ");
    fgets(buffer, sizeof(buffer), stdin);

    for (int i = 0; buffer[i]; i++) {
        if (buffer[i] == '\n') break;
        if (!isdigit(buffer[i])) return -1;
    }

    return atoi(buffer);
}

int main() {
    int choice;

    while (1) {
        printf("\n====== SIMPLE TELEPHONE DIRECTORY ======\n");
        printf("1. Add Contact\n");
        printf("2. View All Contacts\n");
        printf("3. Search Contact\n");
        printf("4. Update Contact\n");
        printf("5. Delete Contact\n");
        printf("6. Exit\n");

        choice = getChoice();

        switch (choice) {
            case 1: addContact(); 
                break;
            case 2: viewContacts(); 
                break;
            case 3: searchContact(); 
                break;
            case 4: updateContact(); 
                break;
            case 5: deleteContact(); 
                break;
            case 6: exit(0);
            default:
                printf("Invalid choice. Please enter a number between 1-6.\n");
        }
    }
}

void addContact() {
    FILE *fp = fopen(FILE_NAME, "rb");
    struct Contact c, temp;

    if (!fp) {
        fp = fopen(FILE_NAME, "wb");  
        if (!fp) {
            printf("Error opening file.\n");
            return;
        }
    }

    printf("Enter Name: ");
    fgets(c.name, sizeof(c.name), stdin);
    c.name[strcspn(c.name, "\n")] = 0;

    if (strlen(c.name) == 0) {
        printf("Name cannot be empty. Contact NOT saved.\n");
        fclose(fp);
        return;
    }

    // Duplicate name check
    while (fread(&temp, sizeof(temp), 1, fp)) {
        if (strcasecmp(temp.name, c.name) == 0) {
            printf("\n A contact with this name already exists! Duplicate not allowed.\n");
            fclose(fp);
            return;
        }
    }

    fclose(fp);

    printf("Enter Phone: ");
    fgets(c.phone, sizeof(c.phone), stdin);
    c.phone[strcspn(c.phone, "\n")] = 0;

    printf("Enter Address: ");     // NEW FIELD
    fgets(c.address, sizeof(c.address), stdin);
    c.address[strcspn(c.address, "\n")] = 0;

    fp = fopen(FILE_NAME, "ab");
    fwrite(&c, sizeof(c), 1, fp);
    fclose(fp);

    printf("Contact added successfully!\n");
}

void viewContacts() {
    FILE *fp = fopen(FILE_NAME, "rb");
    struct Contact c;
    int count = 0;

    if (!fp) {
        printf("No contacts found.\n");
        return;
    }

    printf("\n===== CONTACT LIST =====\n");

    while (fread(&c, sizeof(c), 1, fp)) {
        printf("Name    : %s\n", c.name);
        printf("Phone   : %s\n", c.phone);
        printf("Address : %s\n", c.address);   
        printf("-------------------------\n");
        count++;
    }

    if (count == 0)
        printf("No contacts in directory.\n");

    fclose(fp);
}

void searchContact() {
    FILE *fp = fopen(FILE_NAME, "rb");
    struct Contact c;
    char name[50];
    int found = 0;

    if (!fp) {
        printf("No contacts found.\n");
        return;
    }

    printf("Enter name to search: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;

    while (fread(&c, sizeof(c), 1, fp)) {
        if (strcasecmp(c.name, name) == 0) {
            printf("\nContact Found:\n");
            printf("Name    : %s\n", c.name);
            printf("Phone   : %s\n", c.phone);
            printf("Address : %s\n", c.address);   
            found = 1;
            break;
        }
    }

    if (!found)
        printf("No contact found.\n");

    fclose(fp);
}

void updateContact() {
    FILE *fp = fopen(FILE_NAME, "rb+");
    struct Contact c;
    char name[50];
    int found = 0;

    if (!fp) {
        printf("No contacts found.\n");
        return;
    }

    printf("Enter name of contact to update: ");
    fgets(name, 50, stdin);
    name[strcspn(name, "\n")] = 0;

    while (fread(&c, sizeof(c), 1, fp)) {
        if (strcasecmp(c.name, name) == 0) {
            found = 1;

            printf("Enter new phone: ");
            fgets(c.phone, sizeof(c.phone), stdin);
            c.phone[strcspn(c.phone, "\n")] = 0;

            printf("Enter new address: ");           
            fgets(c.address, sizeof(c.address), stdin);
            c.address[strcspn(c.address, "\n")] = 0;

            fseek(fp, -(long)sizeof(c), SEEK_CUR);
            fwrite(&c, sizeof(c), 1, fp);

            printf("Contact updated!\n");
            break;
        }
    }

    if (!found)
        printf("Contact not found.\n");

    fclose(fp);
}

void deleteContact() {
    FILE *fp = fopen(FILE_NAME, "rb");
    FILE *temp = fopen("temp.dat", "wb");
    struct Contact c;
    char name[50];
    int found = 0;

    if (!fp || !temp) {
        printf("Error opening file.\n");
        return;
    }

    printf("Enter name to delete: ");
    fgets(name, 50, stdin);
    name[strcspn(name, "\n")] = 0;

    while (fread(&c, sizeof(c), 1, fp)) {
        if (strcasecmp(c.name, name) == 0) {
            found = 1;
            continue;
        }
        fwrite(&c, sizeof(c), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove(FILE_NAME);
    rename("temp.dat", FILE_NAME);

    if (found)
        printf("Contact deleted.\n");
    else
        printf("Contact not found.\n");
}
