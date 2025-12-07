#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>

#include "student.h"
#include "beautify.h"
#include "fileio.h"

// ===================== CHECK INTEGER =====================

int isInteger(const char *s) {
    int i = 0;

    while (s[i] == ' ') i++;

    if (s[i] == '-') return 0;

    if (s[i] == '+') i++;

    int digitFound = 0;

    for (; s[i] != '\0'; i++) {
        if (!isdigit((unsigned char)s[i])) {
            return 0;
        }
        digitFound = 1;
    }

    return digitFound;
}

void inputInt(int *target, const char *prompt) {
    char buf[100];

    while (1) {
        printf("%s", prompt);

        if (!fgets(buf, sizeof(buf), stdin))
            continue;

        buf[strcspn(buf, "\n")] = '\0';

        if (!isInteger(buf)) {
            printf("? Please enter a valid integer.\n");
            continue;
        }

        *target = atoi(buf);
        return;
    }
}

// ===================== CHECK FLOAT =====================

int isFloat(const char *str) {
    int i = 0, dotCount = 0, digitCount = 0;

    while (str[i] == ' ') i++;

    if (str[i] == '-') i++;

    for (; str[i] != '\0'; i++) {
        if (str[i] == '.') {
            dotCount++;
            if (dotCount > 1)
                return 0;
        }
        else if (!isdigit((unsigned char)str[i])) {
            return 0;
        }
        else {
            digitCount++;
        }
    }

    return digitCount > 0;
}

void inputFloat(float *target, const char *prompt) {
    char buf[100];

    while (1) {
        printf("%s", prompt);

        if (!fgets(buf, sizeof(buf), stdin))
            continue;

        buf[strcspn(buf, "\n")] = '\0';

        if (!isFloat(buf)) {
            printf("? Please enter a valid number.\n");
            continue;
        }

        *target = atof(buf);
        return;
    }
}

// ===================== VALIDATION =====================

// GPA
int validateGPA(float gpa) {
    if (gpa >= 0.0f && gpa <= 4.0f) {
        printf("? Valid GPA\n");
        return 1;
    }
    else {
        printf("? Invalid GPA! Must be between 0.0 and 4.0\n");
        return 0;
    }
}

// Leap year
int isLeapYear(int year) {
    return (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
}

// Date
int validateDate(DMY dob) {
    int d = dob.date;
    int m = dob.month;
    int y = dob.year;

    if (d <= 0 || m <= 0 || y <= 0) {
        printf("? Invalid date! Please check day/month/year values.");
        return 0;
    }

    if (y < 1900) {
        printf("? Invalid date! Please check day/month/year values.");
        return 0;
    }

    if (m < 1 || m > 12) {
        printf("? Invalid date! Please check day/month/year values.");
        return 0;
    }

    int maxDay;
    if (m == 2) maxDay = isLeapYear(y) ? 29 : 28;
    else if (m == 4 || m == 6 || m == 9 || m == 11) maxDay = 30;
    else maxDay = 31;

    if (d > maxDay) {
        printf("? Invalid date! Please check day/month/year values.");
        return 0;
    }

    time_t t = time(NULL);
    struct tm *now = localtime(&t);

    int curD = now->tm_mday;
    int curM = now->tm_mon + 1;
    int curY = now->tm_year + 1900;

    if (y > curY ||
       (y == curY && m > curM) ||
       (y == curY && m == curM && d > curD))
    {
        printf("? Invalid date! Please check day/month/year values.");
        return 0;
    }

    int age = curY - y;
    if (curM < m || (curM == m && curD < d))
        age--;

    if (age < 18) {
        printf("? Invalid date of birth! Student must be at least 18 years old.\n");
        return 0;
    }

    printf("? Valid date\n");
    return 1;
}

// Name
int validateName(char name[]) {

    beautifyName(name);

    int len = strlen(name);

    if (len > 0 && name[len - 1] == '\n') {
        name[len - 1] = '\0';
        len--;
    }

    if (name[0] == '\0' || len == 0) {
        printf("? Empty name.\n");
        return 0;
    }

    if (len > MAX_NAME_LENGTH) {
        printf("? Name longer than specified (max 50 characters).\n");
        return 0;
    }

    for (int i = 0; name[i] != '\0'; i++) {
        char c = name[i];

        if (!((c >= 'A' && c <= 'Z') ||
              (c >= 'a' && c <= 'z') ||
               c == ' ')) {
            printf("? Name contains invalid characters.\n");
            return 0;
        }
    }

    printf("? Valid name.\n");
    return 1;
}

// ID check
int isIDExistInMemory(char id[]) {
    for (int i = 0; i < studentCount; i++) {
        if (strcmp(students[i].id, id) == 0) {
            return 1;
        }
    }
    return 0;
}

int isIDExistInFile(char id[]) {
    FILE *f = fopen("students.dat", "rb");
    if (!f) return 0;

    Student s;
    while (fread(&s, sizeof(Student), 1, f) == 1) {
        if (strcmp(s.id, id) == 0) {
            fclose(f);
            return 1;
        }
    }

    fclose(f);
    return 0;
}

int isDuplicateID(char id[]) {
    return isIDExistInMemory(id) || isIDExistInFile(id);
}

int validateID(char id[]) {
    beautifyID(id);

    int len = 0;

    for (int i = 0; id[i] != '\0'; i++) {
        char c = id[i];

        if (!isalnum((unsigned char)c)) {
            printf("? Invalid ID, only letters and digits allowed.\n");
            return 0;
        }

        len++;
    }

    if (len == 0) {
        printf("? ID cannot be empty.\n");
        return 0;
    }
    else if (len > 36) {
        printf("? ID can contain up to 36 characters (current: %d)\n", len);
        return 0;
    }

    if (isDuplicateID(id)) {
        printf("? ID already exists in database or memory.\n");
        return 0;
    }

    printf("? Valid ID.\n");
    return 1;
}
