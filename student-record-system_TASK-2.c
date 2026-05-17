#include <stdio.h>
#include <string.h>

struct Student {
    int rollNo;
    char name[50];
    int age;
    char branch[30];
    float cgpa;
};

void addStudent() {
    FILE *fp;
    struct Student s;

    fp = fopen("students.dat", "ab");

    printf("Enter Roll No: ");
    scanf("%d", &s.rollNo);

    printf("Enter Name: ");
    scanf(" %[^\n]", s.name);

    printf("Enter Age: ");
    scanf("%d", &s.age);

    printf("Enter Branch: ");
    scanf(" %[^\n]", s.branch);

    printf("Enter CGPA: ");
    scanf("%f", &s.cgpa);

    fwrite(&s, sizeof(struct Student), 1, fp);

    fclose(fp);

    printf("Student added successfully!\n");
}

void displayAll() {
    FILE *fp;
    struct Student s;

    fp = fopen("students.dat", "rb");

    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }

    printf("\n--- All Students ---\n");

    while (fread(&s, sizeof(struct Student), 1, fp) == 1) {
        printf("Roll No : %d\n", s.rollNo);
        printf("Name    : %s\n", s.name);
        printf("Age     : %d\n", s.age);
        printf("Branch  : %s\n", s.branch);
        printf("CGPA    : %.2f\n", s.cgpa);
        printf("--------------------\n");
    }

    fclose(fp);
}

void searchStudent() {
    FILE *fp;
    struct Student s;
    int roll;
    int found = 0;

    printf("Enter Roll No to search: ");
    scanf("%d", &roll);

    fp = fopen("students.dat", "rb");

    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }

    while (fread(&s, sizeof(struct Student), 1, fp) == 1) {
        if (s.rollNo == roll) {
            printf("Roll No : %d\n", s.rollNo);
            printf("Name    : %s\n", s.name);
            printf("Age     : %d\n", s.age);
            printf("Branch  : %s\n", s.branch);
            printf("CGPA    : %.2f\n", s.cgpa);
            found = 1;
        }
    }

    if (found == 0) {
        printf("Student not found.\n");
    }

    fclose(fp);
}

void deleteStudent() {
    FILE *fp;
    FILE *temp;
    struct Student s;
    int roll;
    int found = 0;

    printf("Enter Roll No to delete: ");
    scanf("%d", &roll);

    fp = fopen("students.dat", "rb");
    temp = fopen("temp.dat", "wb");

    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }

    while (fread(&s, sizeof(struct Student), 1, fp) == 1) {
        if (s.rollNo == roll) {
            found = 1;
        } else {
            fwrite(&s, sizeof(struct Student), 1, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    remove("students.dat");
    rename("temp.dat", "students.dat");

    if (found == 1) {
        printf("Student deleted successfully!\n");
    } else {
        printf("Student not found.\n");
    }
}

void updateStudent() {
    FILE *fp;
    FILE *temp;
    struct Student s;
    int roll;
    int found = 0;

    printf("Enter Roll No to update: ");
    scanf("%d", &roll);

    fp = fopen("students.dat", "rb");
    temp = fopen("temp.dat", "wb");

    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }

    while (fread(&s, sizeof(struct Student), 1, fp) == 1) {
        if (s.rollNo == roll) {
            found = 1;

            printf("Enter new Name: ");
            scanf(" %[^\n]", s.name);

            printf("Enter new Age: ");
            scanf("%d", &s.age);

            printf("Enter new Branch: ");
            scanf(" %[^\n]", s.branch);

            printf("Enter new CGPA: ");
            scanf("%f", &s.cgpa);
        }

        fwrite(&s, sizeof(struct Student), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove("students.dat");
    rename("temp.dat", "students.dat");

    if (found == 1) {
        printf("Student updated successfully!\n");
    } else {
        printf("Student not found.\n");
    }
}

int main() {
    int choice;

    while (1) {
        printf("\n--- Student Management System ---\n");
        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student\n");
        printf("4. Delete Student\n");
        printf("5. Update Student\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            addStudent();
        } else if (choice == 2) {
            displayAll();
        } else if (choice == 3) {
            searchStudent();
        } else if (choice == 4) {
            deleteStudent();
        } else if (choice == 5) {
            updateStudent();
        } else if (choice == 6) {
            printf("Goodbye!\n");
            break;
        } else {
            printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}