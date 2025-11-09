#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    int id;
    char name[50];
    char roomNo[10];
    char phone[15];
    float rent;
};

void addRecord();
void displayRecords();
void searchRecord();
void updateRecord();
void deleteRecord();

int main() {
    int choice;
    while (1) {
        printf("\n========== PG HOSTEL MANAGEMENT SYSTEM ==========\n");
        printf("1. Add Record\n");
        printf("2. Display All Records\n");
        printf("3. Search Record by ID\n");
        printf("4. Update Record\n");
        printf("5. Delete Record\n");
        printf("6. Save & Exit\n");
        printf("-------------------------------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // clear newline

        switch (choice) {
            case 1: addRecord(); break;
            case 2: displayRecords(); break;
            case 3: searchRecord(); break;
            case 4: updateRecord(); break;
            case 5: deleteRecord(); break;
            case 6:
                printf("\nAll changes saved. Exiting the system.\n");
                exit(0);
            default:
                printf("\nInvalid choice! Try again.\n");
        }
    }
    return 0;
}

void addRecord() {
    FILE *fp;
    struct Student s;
    fp = fopen("pg_hostel.txt", "a");  // append mode to keep old data
    if (fp == NULL) {
        printf("\nError opening file!\n");
        return;
    }

    printf("\nEnter Student ID: ");
    scanf("%d", &s.id);
    getchar();
    printf("Enter Name: ");
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = '\0';
    printf("Enter Room Number: ");
    scanf("%s", s.roomNo);
    printf("Enter Phone Number: ");
    scanf("%s", s.phone);
    printf("Enter Rent: ");
    scanf("%f", &s.rent);

    fprintf(fp, "%d,%s,%s,%s,%.2f\n", s.id, s.name, s.roomNo, s.phone, s.rent);
    fclose(fp);
    printf("\nRecord added and saved successfully!\n");
}

void displayRecords() {
    FILE *fp;
    struct Student s;
    char line[200];
    fp = fopen("pg_hostel.txt", "r");
    if (fp == NULL) {
        printf("\nNo records found!\n");
        return;
    }

    printf("\n=========== ALL PG HOSTEL RECORDS ===========\n");
    printf("%-5s %-20s %-10s %-15s %-8s\n", "ID", "Name", "RoomNo", "Phone", "Rent");
    printf("-------------------------------------------------------------\n");

    while (fgets(line, sizeof(line), fp)) {
        sscanf(line, "%d,%[^,],%[^,],%[^,],%f", &s.id, s.name, s.roomNo, s.phone, &s.rent);
        printf("%-5d %-20s %-10s %-15s %-8.2f\n", s.id, s.name, s.roomNo, s.phone, s.rent);
    }

    fclose(fp);
}

void searchRecord() {
    FILE *fp;
    struct Student s;
    char line[200];
    int id, found = 0;
    fp = fopen("pg_hostel.txt", "r");
    if (fp == NULL) {
        printf("\nNo records found!\n");
        return;
    }

    printf("\nEnter ID to search: ");
    scanf("%d", &id);

    while (fgets(line, sizeof(line), fp)) {
        sscanf(line, "%d,%[^,],%[^,],%[^,],%f", &s.id, s.name, s.roomNo, s.phone, &s.rent);
        if (s.id == id) {
            printf("\nRecord Found:\n");
            printf("ID: %d\nName: %s\nRoom No: %s\nPhone: %s\nRent: %.2f\n",
                   s.id, s.name, s.roomNo, s.phone, s.rent);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nNo record found with ID %d.\n", id);

    fclose(fp);
}

void updateRecord() {
    FILE *fp, *temp;
    struct Student s;
    char line[200];
    int id, found = 0;

    fp = fopen("pg_hostel.txt", "r");
    temp = fopen("temp.txt", "w");
    if (fp == NULL || temp == NULL) {
        printf("\nError opening files!\n");
        return;
    }

    printf("\nEnter ID to update: ");
    scanf("%d", &id);
    getchar();

    while (fgets(line, sizeof(line), fp)) {
        sscanf(line, "%d,%[^,],%[^,],%[^,],%f", &s.id, s.name, s.roomNo, s.phone, &s.rent);
        if (s.id == id) {
            printf("\nEnter New Name: ");
            fgets(s.name, sizeof(s.name), stdin);
            s.name[strcspn(s.name, "\n")] = '\0';
            printf("Enter New Room Number: ");
            scanf("%s", s.roomNo);
            printf("Enter New Phone Number: ");
            scanf("%s", s.phone);
            printf("Enter New Rent: ");
            scanf("%f", &s.rent);
            found = 1;
        }
        fprintf(temp, "%d,%s,%s,%s,%.2f\n", s.id, s.name, s.roomNo, s.phone, s.rent);
    }

    fclose(fp);
    fclose(temp);
    remove("pg_hostel.txt");
    rename("temp.txt", "pg_hostel.txt");

    if (found)
        printf("\nRecord updated successfully!\n");
    else
        printf("\n Record not found!\n");
}

void deleteRecord() {
    FILE *fp, *temp;
    struct Student s;
    char line[200];
    int id, found = 0;

    fp = fopen("pg_hostel.txt", "r");
    temp = fopen("temp.txt", "w");
    if (fp == NULL || temp == NULL) {
        printf("\nError opening files!\n");
        return;
    }

    printf("\nEnter ID to delete: ");
    scanf("%d", &id);

    while (fgets(line, sizeof(line), fp)) {
        sscanf(line, "%d,%[^,],%[^,],%[^,],%f", &s.id, s.name, s.roomNo, s.phone, &s.rent);
        if (s.id != id)
            fprintf(temp, "%d,%s,%s,%s,%.2f\n", s.id, s.name, s.roomNo, s.phone, s.rent);
        else
            found = 1;
    }

    fclose(fp);
    fclose(temp);
    remove("pg_hostel.txt");
    rename("temp.txt", "pg_hostel.txt");

    if (found)
        printf("\nRecord deleted successfully!\n");
    else
        printf("\n Record not found!\n");
}