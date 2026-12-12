#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Login {
    char username[30];
    char date[20];
    char time[10];
    int status;
};

void addRecord();
void viewRecords();
void searchUser();
void securityReport();

int main() {
    int choice;

    while (1) {
        printf("\n====================================");
        printf("\n CYBER SECURITY LOG MANAGEMENT");
        printf("\n====================================");
        printf("\n1. Add Login Record");
        printf("\n2. View Login History");
        printf("\n3. Search User");
        printf("\n4. Security Report");
        printf("\n5. Exit");
        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            return 1;
        }

        switch (choice) {
            case 1:
                addRecord();
                break;

            case 2:
                viewRecords();
                break;

            case 3:
                searchUser();
                break;

            case 4:
                securityReport();
                break;

            case 5:
                printf("\nThank you!\n");
                exit(0);

            default:
                printf("\nInvalid choice!\n");
        }
    }

    return 0;
}

void addRecord() {
    FILE *fp;
    struct Login l;

    fp = fopen("login_logs.dat", "ab");

    if (fp == NULL) {
        printf("File cannot be opened!\n");
        return;
    }

    printf("\nEnter Username: ");
    scanf("%29s", l.username);

    printf("Enter Date (DD-MM-YYYY): ");
    scanf("%19s", l.date);

    printf("Enter Time (HH:MM): ");
    scanf("%9s", l.time);

    printf("Login Status (1=Success, 0=Failed): ");
    scanf("%d", &l.status);

    if (l.status != 0 && l.status != 1) {
        printf("Invalid status!\n");
        fclose(fp);
        return;
    }

    fwrite(&l, sizeof(l), 1, fp);

    fclose(fp);

    printf("\nLogin record added successfully!\n");
}

void viewRecords() {
    FILE *fp;
    struct Login l;

    fp = fopen("login_logs.dat", "rb");

    if (fp == NULL) {
        printf("\nNo records found!\n");
        return;
    }

    printf("\n--------- LOGIN HISTORY ---------\n");

    while (fread(&l, sizeof(l), 1, fp) == 1) {
        printf("\nUsername: %s", l.username);
        printf("\nDate: %s", l.date);
        printf("\nTime: %s", l.time);

        if (l.status == 1)
            printf("\nStatus: Successful Login\n");
        else
            printf("\nStatus: Failed Login\n");
    }

    fclose(fp);
}

void searchUser() {
    FILE *fp;
    struct Login l;
    char name[30];
    int found = 0;

    fp = fopen("login_logs.dat", "rb");

    if (fp == NULL) {
        printf("\nNo records found!\n");
        return;
    }

    printf("\nEnter username to search: ");
    scanf("%29s", name);

    while (fread(&l, sizeof(l), 1, fp) == 1) {
        if (strcmp(l.username, name) == 0) {
            printf("\nUsername: %s", l.username);
            printf("\nDate: %s", l.date);
            printf("\nTime: %s", l.time);

            if (l.status == 1)
                printf("\nStatus: Successful Login\n");
            else
                printf("\nStatus: Failed Login\n");

            found = 1;
        }
    }

    if (found == 0)
        printf("\nUser not found!\n");

    fclose(fp);
}

void securityReport() {
    FILE *fp;
    struct Login l;
    int success = 0, failed = 0;

    fp = fopen("login_logs.dat", "rb");

    if (fp == NULL) {
        printf("\nNo records found!\n");
        return;
    }

    while (fread(&l, sizeof(l), 1, fp) == 1) {
        if (l.status == 1)
            success++;
        else
            failed++;
    }

    printf("\n------- SECURITY REPORT -------");
    printf("\nSuccessful Logins: %d", success);
    printf("\nFailed Logins: %d", failed);
    printf("\nTotal Login Attempts: %d",
           success + failed);
    printf("\n-------------------------------\n");

    fclose(fp);
}






