#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <limits.h>

#define SUBJECTS 4
#define MAX_STUDENTS 100

struct StudentScore {
    int id;
    char name[50];
    float marks[SUBJECTS];
    float average;
};

char subjectNames[SUBJECTS][30];

void readLine(const char *message, char *output, size_t size) {
    while (1) {
        printf("%s", message);

        if (fgets(output, (int)size, stdin) == NULL) {
            printf("\nInput ended unexpectedly.\n");
            exit(EXIT_FAILURE);
        }

        size_t length = strlen(output);

        if (length > 0 && output[length - 1] == '\n') {
            output[length - 1] = '\0';
        } else {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
                if (ch == EOF) {
                    break;
                }
            }
            printf("Input is too long. Please try again.\n");
            continue;
        }

        char *start = output;
        while (isspace((unsigned char)*start)) {
            start++;
        }

        if (*start == '\0') {
            printf("Input cannot be empty. Please try again.\n");
            continue;
        }

        if (start != output) {
            memmove(output, start, strlen(start) + 1);
        }

        return;
    }
}

int readInt(const char *message, int minimum, int maximum) {
    char line[100];

    while (1) {
        char *end;
        long value;

        printf("%s", message);

        if (fgets(line, sizeof(line), stdin) == NULL) {
            printf("\nInput ended unexpectedly.\n");
            exit(EXIT_FAILURE);
        }

        errno = 0;
        value = strtol(line, &end, 10);

        while (isspace((unsigned char)*end)) {
            end++;
        }

        if (end != line && *end == '\0' && errno != ERANGE &&
            value >= minimum && value <= maximum) {
            return (int)value;
        }

        printf("Invalid input. Enter a whole number between %d and %d.\n",
               minimum, maximum);
    }
}

float readMarks(const char *message) {
    char line[100];

    while (1) {
        char *end;
        float marks;

        printf("%s", message);

        if (fgets(line, sizeof(line), stdin) == NULL) {
            printf("\nInput ended unexpectedly.\n");
            exit(EXIT_FAILURE);
        }

        errno = 0;
        marks = strtof(line, &end);

        while (isspace((unsigned char)*end)) {
            end++;
        }

        if (end != line && *end == '\0' && errno != ERANGE &&
            isfinite(marks) && marks >= 0.0f && marks <= 100.0f) {
            return marks;
        }

        printf("Invalid marks. Enter a number between 0 and 100.\n");
    }
}

void calculateAverage(struct StudentScore students[], int count) {
    for (int i = 0; i < count; i++) {
        float total = 0.0f;

        for (int j = 0; j < SUBJECTS; j++) {
            total += students[i].marks[j];
        }

        students[i].average = total / SUBJECTS;
    }
}

void displayStudents(const struct StudentScore students[], int count) {
    printf("\n========== STUDENT MARKS ==========\n");

    for (int i = 0; i < count; i++) {
        printf("\nID: %d\n", students[i].id);
        printf("Name: %s\n", students[i].name);

        for (int j = 0; j < SUBJECTS; j++) {
            printf("%s: %.2f\n",
                   subjectNames[j], students[i].marks[j]);
        }

        printf("Average: %.2f\n", students[i].average);
    }
}

void findOverallTopper(const struct StudentScore students[], int count) {
    float highest = students[0].average;

    for (int i = 1; i < count; i++) {
        if (students[i].average > highest) {
            highest = students[i].average;
        }
    }

    printf("\n========== OVERALL CLASS TOPPER ==========\n");
    printf("Highest Average: %.2f\n", highest);

    for (int i = 0; i < count; i++) {
        if (students[i].average == highest) {
            printf("ID: %d | Name: %s | Average: %.2f\n",
                   students[i].id, students[i].name,
                   students[i].average);
        }
    }
}

void findSubjectChampions(const struct StudentScore students[], int count) {
    printf("\n========== SUBJECT CHAMPIONS ==========\n");

    for (int j = 0; j < SUBJECTS; j++) {
        float highest = students[0].marks[j];

        for (int i = 1; i < count; i++) {
            if (students[i].marks[j] > highest) {
                highest = students[i].marks[j];
            }
        }

        printf("\nSubject: %s\n", subjectNames[j]);
        printf("Highest Marks: %.2f\n", highest);

        for (int i = 0; i < count; i++) {
            if (students[i].marks[j] == highest) {
                printf("ID: %d | Name: %s | Marks: %.2f\n",
                       students[i].id, students[i].name,
                       students[i].marks[j]);
            }
        }
    }
}

int main(void) {
    struct StudentScore students[MAX_STUDENTS];
    int count;

    printf("========================================\n");
    printf(" MULTI-SUBJECT TOPPER & SUBJECT CHAMPION\n");
    printf("========================================\n");

    printf("\nEnter names of four subjects:\n");

    for (int i = 0; i < SUBJECTS; i++) {
        char prompt[40];
        snprintf(prompt, sizeof(prompt), "Subject %d: ", i + 1);
        readLine(prompt, subjectNames[i], sizeof(subjectNames[i]));
    }

    count = readInt("\nEnter number of students: ", 1, MAX_STUDENTS);

    for (int i = 0; i < count; i++) {
        char prompt[100];

        printf("\nEnter details of Student %d\n", i + 1);

        students[i].id = readInt("Enter Student ID: ", 1, INT_MAX);
        readLine("Enter Student Name: ",
                 students[i].name, sizeof(students[i].name));

        for (int j = 0; j < SUBJECTS; j++) {
            snprintf(prompt, sizeof(prompt),
                     "Enter marks in %s: ", subjectNames[j]);
            students[i].marks[j] = readMarks(prompt);
        }
    }

    calculateAverage(students, count);
    displayStudents(students, count);
    findOverallTopper(students, count);
    findSubjectChampions(students, count);

    printf("\n========================================\n");
    printf("       PROJECT COMPLETED SUCCESSFULLY\n");
    printf("========================================\n");

    return 0;
}
