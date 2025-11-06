#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MST_SUBJECTS 5
#define FINAL_SUBJECTS 8

const char *mst_subjects[MST_SUBJECTS] = {"c", "fds", "ie", "os", "mf"};
const char *final_subjects[FINAL_SUBJECTS] = {"c", "fds", "ie", "os", "mf", "uhl", "dti", "dse"};

struct Student {
    char name[50];
    int roll;
    float mst1[MST_SUBJECTS];
    float mst2[MST_SUBJECTS];
    float final[FINAL_SUBJECTS];
    float total, average;
    char passFail[10];
};

char* getPassFail(float avg) {
    return avg >= 40 ? "Pass" : "Fail";
}

void writeCSVHeader() {
    FILE *fp = fopen("grades.txt", "r");
    if (fp) {
        fclose(fp);
        return; // File exists, don't write header
    }
    fp = fopen("grades.csv", "w");
    fprintf(fp, "student name,roll no");
    for (int i = 0; i < MST_SUBJECTS; i++) fprintf(fp, ",mst1-%s", mst_subjects[i]);
    for (int i = 0; i < MST_SUBJECTS; i++) fprintf(fp, ",mst2-%s", mst_subjects[i]);
    for (int i = 0; i < FINAL_SUBJECTS; i++) fprintf(fp, ",final-%s", final_subjects[i]);
    fprintf(fp, ",average,pass/fail\n");
    fclose(fp);
}

void addStudent() {
    struct Student s;
    FILE *fp = fopen("grades.csv", "a");

    printf("Enter student name: ");
    scanf(" %[^\n]", s.name);
    printf("Enter roll number: ");
    scanf("%d", &s.roll);

    s.total = 0;
    printf("\nEnter MST1 marks (out of 20):\n");
    for (int i = 0; i < MST_SUBJECTS; i++) {
        printf("  %s: ", mst_subjects[i]);
        scanf("%f", &s.mst1[i]);
        s.total += s.mst1[i];
    }
    printf("\nEnter MST2 marks (out of 20):\n");
    for (int i = 0; i < MST_SUBJECTS; i++) {
        printf("  %s: ", mst_subjects[i]);
        scanf("%f", &s.mst2[i]);
        s.total += s.mst2[i];
    }
    printf("\nEnter Final marks (out of 60):\n");
    for (int i = 0; i < FINAL_SUBJECTS; i++) {
        printf("  %s: ", final_subjects[i]);
        scanf("%f", &s.final[i]);
        s.total += s.final[i];
    }

    int total_papers = MST_SUBJECTS * 2 + FINAL_SUBJECTS;
    float max_total = MST_SUBJECTS * 20 * 2 + FINAL_SUBJECTS * 60;
    s.average = (s.total / max_total) * 100;
    strcpy(s.passFail, getPassFail(s.average));

    // Save as CSV
    fprintf(fp, "%s,%d", s.name, s.roll);
    for (int i = 0; i < MST_SUBJECTS; i++) fprintf(fp, ",%.2f", s.mst1[i]);
    for (int i = 0; i < MST_SUBJECTS; i++) fprintf(fp, ",%.2f", s.mst2[i]);
    for (int i = 0; i < FINAL_SUBJECTS; i++) fprintf(fp, ",%.2f", s.final[i]);
    fprintf(fp, ",%.2f,%s\n", s.average, s.passFail);

    fclose(fp);
    printf("Student record added!\n");
}

void viewStudents() {
    struct Student s;
    FILE *fp = fopen("grades.csv", "r");
    char line[1024];

    if (!fp) {
        printf("No student records found.\n");
        return;
    }

    fgets(line, sizeof(line), fp); // Skip header
    printf("\n--- Student Grades ---\n");
    while (fgets(line, sizeof(line), fp)) {
        char *token = strtok(line, ",");
        strcpy(s.name, token);
        token = strtok(NULL, ",");
        s.roll = atoi(token);

        for (int i = 0; i < MST_SUBJECTS; i++) {
            token = strtok(NULL, ",");
            s.mst1[i] = atof(token);
        }
        for (int i = 0; i < MST_SUBJECTS; i++) {
            token = strtok(NULL, ",");
            s.mst2[i] = atof(token);
        }
        for (int i = 0; i < FINAL_SUBJECTS; i++) {
            token = strtok(NULL, ",");
            s.final[i] = atof(token);
        }
        token = strtok(NULL, ",");
        s.average = atof(token);
        token = strtok(NULL, ",\n");
        strcpy(s.passFail, token);

        printf("Name: %s\nRoll: %d\n", s.name, s.roll);
        printf("MST1 marks: ");
        for (int i = 0; i < MST_SUBJECTS; i++) printf("%s: %.2f ", mst_subjects[i], s.mst1[i]);
        printf("\nMST2 marks: ");
        for (int i = 0; i < MST_SUBJECTS; i++) printf("%s: %.2f ", mst_subjects[i], s.mst2[i]);
        printf("\nFinal marks: ");
        for (int i = 0; i < FINAL_SUBJECTS; i++) printf("%s: %.2f ", final_subjects[i], s.final[i]);
        printf("\nAverage: %.2f\nPass/Fail: %s\n\n", s.average, s.passFail);
    }
    fclose(fp);
}

int main() {
    int choice;
    writeCSVHeader();
    do {
        printf("\n1. Add Student\n2. View Students\n3. Exit\nChoose: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: addStudent(); break;
            case 2: viewStudents(); break;
            case 3: printf("Exiting...\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 3);
    return 0;
}