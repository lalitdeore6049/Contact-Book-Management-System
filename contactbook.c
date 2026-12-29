
#include <stdio.h>
#include <string.h>

struct Contact {
    int id;
    char name[30], mobile[15], email[40], address[50];
    char favorite[5];
};

struct Contact c[100];
int n = 0;

// Save contacts in file
void save() {
    FILE *fp = fopen("contacts.csv", "w");

    fprintf(fp, "ID,Name,Mobile,Email,Address,Favorite\n");

    for (int i = 0; i < n; i++) {
        fprintf(fp, "%d,%s,%s,%s,%s,%s\n",
        c[i].id, c[i].name, c[i].mobile,
        c[i].email, c[i].address, c[i].favorite);
    }

    fclose(fp);
}

// Load contacts from file
void load() {
    FILE *fp = fopen("contacts.csv", "r");

    if (fp == NULL)
        return;

    char line[200];
    fgets(line, sizeof(line), fp);

    while (fscanf(fp, "%d,%29[^,],%14[^,],%39[^,],%49[^,],%4s",
        &c[n].id, c[n].name, c[n].mobile,
        c[n].email, c[n].address, c[n].favorite) == 6) {
        n++;
        if (n == 100)
            break;
    }

    fclose(fp);
}

// Add contact
void add() {
    c[n].id = n + 1;

    printf("Enter Name: ");
    scanf(" %29[^\n]", c[n].name);

    do {
    int valid = 1;

    printf("Enter 10 Digit Mobile Number: ");
    scanf("%14s", c[n].mobile);

    if (strlen(c[n].mobile) != 10) {
        valid = 0;
    }

    for (int j = 0; j < 10 && valid == 1; j++) {
        if (c[n].mobile[j] < '0' || c[n].mobile[j] > '9') {
            valid = 0;
        }
    }

    if (valid == 0) {
        printf("Invalid! Enter exactly 10 numeric digits.\n");
    }

} while (strlen(c[n].mobile) != 10 ||
         strspn(c[n].mobile, "0123456789") != 10);

    printf("Enter Email: ");
    scanf("%39s", c[n].email);

    printf("Enter Address: ");
    scanf(" %49[^\n]", c[n].address);

    strcpy(c[n].favorite, "No");

    n++;
    save();

    printf("Contact Added!\n");
}

// View contacts
void view() {
    for (int i = 0; i < n; i++) {
        printf("\nID: %d", c[i].id);
        printf("\nName: %s", c[i].name);
        printf("\nMobile: %s", c[i].mobile);
        printf("\nEmail: %s", c[i].email);
        printf("\nAddress: %s", c[i].address);
        printf("\nFavorite: %s\n", c[i].favorite);
    }

    if (n == 0)
        printf("No Contacts!\n");
}

// Search contact
void search() {
    int id, found = 0;

    printf("Enter Contact ID: ");
    scanf("%d", &id);

    for (int i = 0; i < n; i++) {
        if (c[i].id == id) {
            printf("Name: %s\nMobile: %s\n",
                   c[i].name, c[i].mobile);
            found = 1;
        }
    }

    if (found == 0)
        printf("Contact Not Found!\n");
}

// Update contact

void update() {
    int id, found = 0, choice;

    printf("\nEnter Contact ID to Update: ");
    scanf("%d", &id);

    for (int i = 0; i < n; i++) {

        if (c[i].id == id) {

            found = 1;

            printf("\n--- CONTACT FOUND ---\n");
            printf("Name: %s\n", c[i].name);
            printf("Mobile: %s\n", c[i].mobile);
            printf("Email: %s\n", c[i].email);
            printf("Address: %s\n", c[i].address);

            printf("\nWhat do you want to update?");
            printf("\n1. Name");
            printf("\n2. Mobile");
            printf("\n3. Email");
            printf("\n4. Address");

            printf("\nEnter your choice: ");
            scanf("%d", &choice);

            switch (choice) {

                case 1:
                    printf("Enter New Name: ");
                    scanf(" %29[^\n]", c[i].name);
                    printf("\nName Updated Successfully!\n");
                    break;

                case 2:
    do {
        printf("Enter New 10 Digit Mobile Number: ");
        scanf("%14s", c[i].mobile);

        if (strlen(c[i].mobile) != 10 ||
            strspn(c[i].mobile, "0123456789") != 10) {

            printf("Invalid! Enter exactly 10 numeric digits.\n");
        }

    } while (strlen(c[i].mobile) != 10 ||
             strspn(c[i].mobile, "0123456789") != 10);

    printf("\nMobile Updated Successfully!\n");
    break;

                case 3:
                    printf("Enter New Email: ");
                    scanf("%39s", c[i].email);
                    printf("\nEmail Updated Successfully!\n");
                    break;

                case 4:
                    printf("Enter New Address: ");
                    scanf(" %49[^\n]", c[i].address);
                    printf("\nAddress Updated Successfully!\n");
                    break;

                default:
                    printf("\nInvalid Choice!\n");
                    return;
            }

            save();
            break;
        }
    }

    if (found == 0) {
        printf("\nContact Not Found!\n");
    }
}


// Delete contact
void delete() {
    int id, found = 0;

    printf("Enter Contact ID: ");
    scanf("%d", &id);

    for (int i = 0; i < n; i++) {
        if (c[i].id == id) {
            for (int j = i; j < n - 1; j++)
                c[j] = c[j + 1];

            n--;
            save();

            printf("Contact Deleted!\n");
            found = 1;
            break;
        }
    }

    if (found == 0)
        printf("Contact Not Found!\n");
}

// Mark or unmark favorite
void favorite() {
    int id;

    printf("Enter Contact ID: ");
    scanf("%d", &id);

    for (int i = 0; i < n; i++) {
        if (c[i].id == id) {
            if (strcmp(c[i].favorite, "Yes") == 0)
                strcpy(c[i].favorite, "No");
            else
                strcpy(c[i].favorite, "Yes");

            save();
            printf("Favorite Updated!\n");
            return;
        }
    }

    printf("Contact Not Found!\n");
}

// View favorite contacts
void viewFavorite() {
    for (int i = 0; i < n; i++) {
        if (strcmp(c[i].favorite, "Yes") == 0) {
            printf("\nID: %d", c[i].id);
            printf("\nName: %s", c[i].name);
            printf("\nMobile: %s\n", c[i].mobile);
        }
    }
}

// Count contacts
void total() {
    printf("Total Contacts: %d\n", n);
}

// Main function
int main() {
    int ch;

    load();

    do {
        printf("\n--- CONTACT BOOK ---");
        printf("\n1. Add Contact");
        printf("\n2. View Contacts");
        printf("\n3. Search Contact");
        printf("\n4. Update Contact");
        printf("\n5. Delete Contact");
        printf("\n6. Mark/Unmark Favorite");
        printf("\n7. View Favorites");
        printf("\n8. Count Contacts");
        printf("\n9. Exit");

        printf("\nEnter Choice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1: add(); break;
            case 2: view(); break;
            case 3: search(); break;
            case 4: update(); break;
            case 5: delete(); break;
            case 6: favorite(); break;
            case 7: viewFavorite(); break;
            case 8: total(); break;
            case 9: printf("Thank You!\n"); break;
            default: printf("Invalid Choice!\n");
        }

    } while (ch != 9);

    return 0;
}
