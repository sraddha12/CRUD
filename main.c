#include <stdio.h>1
#include <stdlib.h>
#include <string.h>
``
struct Student {
    int id;
    char name[50];
    float marks;
};

// Function to add student
void addStudent() {
    FILE *fp;
    struct Student s;

    fp = fopen("students.txt", "a");

    printf("Enter Student ID: ");
    scanf("%d", &s.id);

    getchar();

    printf("Enter Student Name: ");
    fgets(s.name, sizeof(s.name), stdin);

    s.name[strcspn(s.name, "\n")] = 0;

    printf("Enter Marks: ");
    scanf("%f", &s.marks);

    fprintf(fp, "%d %s %.2f\n", s.id, s.name, s.marks);

    fclose(fp);

    printf("\nStudent Record Added Successfully!\n");
}

// Function to view students
void viewStudents() {
    FILE *fp;
    struct Student s;

    fp = fopen("students.txt", "r");

    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    printf("\n--- Student Records ---\n");

    while (fscanf(fp, "%d %49s %f", &s.id, s.name, &s.marks) != EOF) {
        printf("ID: %d | Name: %s | Marks: %.2f\n",
               s.id, s.name, s.marks);
    }

    fclose(fp);
}

// Function to search student
void searchStudent() {
    FILE *fp;
    struct Student s;
    int searchID, found = 0;

    fp = fopen("students.txt", "r");

    printf("Enter Student ID to Search: ");
    scanf("%d", &searchID);

    while (fscanf(fp, "%d %49s %f",
                  &s.id, s.name, &s.marks) != EOF) {

        if (s.id == searchID) {
            printf("\nStudent Found!\n");
            printf("ID: %d\n", s.id);
            printf("Name: %s\n", s.name);
            printf("Marks: %.2f\n", s.marks);

            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\nStudent Not Found!\n");
    }

    fclose(fp);
}

// Function to delete student
void deleteStudent() {
    FILE *fp, *temp;
    struct Student s;
    int deleteID, found = 0;

    fp = fopen("students.txt", "r");
    temp = fopen("temp.txt", "w");

    printf("Enter Student ID to Delete: ");
    scanf("%d", &deleteID);

    while (fscanf(fp, "%d %49s %f",
                  &s.id, s.name, &s.marks) != EOF) {

        if (s.id == deleteID) {
            found = 1;
            continue;
        }

        fprintf(temp, "%d %s %.2f\n",
                s.id, s.name, s.marks);
    }

    fclose(fp);
    fclose(temp);

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found)
        printf("\nRecord Deleted Successfully!\n");
    else
        printf("\nStudent Not Found!\n");
}

int main() {

    int choice;

    while (1) {

        printf("\n===== Student Management System =====\n");

        printf("1. Add Student\n");
        printf("2. View Students\n");
        printf("3. Search Student\n");
        printf("4. Delete Student\n");
        printf("5. Exit\n");

        printf("Enter Your Choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                addStudent();
                break;

            case 2:
                viewStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                deleteStudent();
                break;

            case 5:
                printf("Exiting Program...\n");
                exit(0);

            default:
                printf("Invalid Choice!\n");
        }
    }

    return 0;
}