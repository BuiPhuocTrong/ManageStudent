#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#include "student.h"
#include "validation.h"
#include "fileio.h"
#include "beautify.h"
#include "features.h"

// =======================================================
// FEATURE 1: ADD STUDENT
// =======================================================

void addStudent(void) {

    int n;
    do {
        inputInt(&n, "Enter number of students to add: ");
        if (n <= 0) {
            printf("❌ Number must be > 0.\n");
        }
    } while (n <= 0);

    Student *list = (Student *)malloc(n * sizeof(Student));
    if (!list) {
        printf("❌ Memory allocation failed.\n");
        return;
    }

    for (int i = 0; i < n; i++) {

        printf("\n=== Enter Student %d ===\n", i + 1);

        // ---- ID ----
        do {
            printf("Enter ID (letters + digits, <=37 chars): ");
            fgets(list[i].id, sizeof(list[i].id), stdin);

            if (!strchr(list[i].id, '\n'))
                while (getchar() != '\n');

            list[i].id[strcspn(list[i].id, "\n")] = '\0';

        } while (!validateID(list[i].id));

        // ---- NAME ----
        do {
            printf("Enter Name: ");
            fgets(list[i].name, sizeof(list[i].name), stdin);

            if (!strchr(list[i].name, '\n'))
                while (getchar() != '\n');

            list[i].name[strcspn(list[i].name, "\n")] = '\0';

        } while (!validateName(list[i].name));

        // ---- DOB ----
        do {
            inputInt(&list[i].dob.date, "Enter DOB - Day (dd): ");
            inputInt(&list[i].dob.month, "Enter DOB - Month (mm): ");
            inputInt(&list[i].dob.year, "Enter DOB - Year (yyyy): ");
        } while (!validateDate(list[i].dob));

        // ---- GPA ----
        do {
            inputFloat(&list[i].gpa, "Enter GPA (0.0 → 4.0): ");
        } while (!validateGPA(list[i].gpa));
    }

    // Save to file?
    int option;
    do {
        inputInt(&option, "\nUpload to data file?\n1: Yes\n0: No\n👉 Your choice: ");
        if (option != 0 && option != 1) {
            printf("❌ Invalid choice! Please enter only 0 or 1.\n");
        }
    } while (option != 0 && option != 1);

    if (option == 0) {
        printf("\n❌ You chose NOT to save.\n");
        free(list);
        printf("\nPress ENTER to return...");
        while (getchar() != '\n');
        return;
    }

    // Append to file
    FILE *f = fopen("students.dat", "ab");
    if (!f) {
        printf("❌ Error opening file!\n");
        free(list);
        return;
    }

    size_t written = fwrite(list, sizeof(Student), n, f);
    fclose(f);

    if (written != n) {
        printf("❌ Error writing file!\n");
        free(list);
        return;
    }

    free(list);

    loadStudentsIntoArray();
    printf("\n✅ Successfully saved %d students!\n", n);

    printf("\nPress ENTER to return...");
    while (getchar() != '\n');
}

// =======================================================
// FEATURE 2: DISPLAY STUDENTS
// =======================================================

void displayStudents(void) {
    studentCount = loadStudentsIntoArray();
    if (studentCount == 0) {
        printf("\n⚠️  The student list is empty!\n");
        printf("\nPress Enter to continue...");
        while (getchar() != '\n');
        return;
    }

    printf("\n┏━━━━━━━━━━━━┳━━━━━━━━━━━━━━━━━━━━━━┳━━━━━━━━━━━━━━┳━━━━━━┓\n");
    printf("┃ %-10s ┃ %-20s ┃ %-12s ┃ %-4s ┃\n",
           "ID", "Name", "D.O.B", "GPA");
    printf("┣━━━━━━━━━━━━╋━━━━━━━━━━━━━━━━━━━━━━╋━━━━━━━━━━━━━━╋━━━━━━┫\n");

    for (int i = 0; i < studentCount; i++) {
        printf("┃ %-10s ┃ %-20s ┃ %02d/%02d/%04d   ┃ %.2f ┃\n",
               students[i].id,
               students[i].name,
               students[i].dob.date,
               students[i].dob.month,
               students[i].dob.year,
               students[i].gpa);
    }

    printf("┗━━━━━━━━━━━━┻━━━━━━━━━━━━━━━━━━━━━━┻━━━━━━━━━━━━━━┻━━━━━━┛\n");

    printf("\nPress ENTER to return...");
    while (getchar() != '\n');
}

// =======================================================
// FEATURE 3: SEARCH STUDENT
// =======================================================

void searchStudent(void) {
    studentCount = loadStudentsIntoArray();

    if (studentCount == 0) {
        printf("\n⚠️  The student list is empty!\n");
        printf("\nPress ENTER to return...");
        while (getchar() != '\n');
        return;
    }

    int choice;

    printf("1. Search by ID (exact)\n");
    printf("2. Search by Name (partial, case-insensitive)\n");

    do {
        inputInt(&choice, "\n👉 Choose an option (1-2): ");
        if (choice < 1 || choice > 2)
            printf("❌ Invalid option! Choose 1 or 2.\n");
    } while (choice < 1 || choice > 2);

    // ============ SEARCH BY ID ============
    if (choice == 1) {
        char id[40];

        printf("\nEnter ID to search: ");
        fgets(id, sizeof(id), stdin);
        if (!strchr(id, '\n')) while (getchar() != '\n');
        id[strcspn(id, "\n")] = '\0';

        int found = -1;
        for (int i = 0; i < studentCount; i++) {
            if (strcmp(students[i].id, id) == 0) {
                found = i; break;
            }
        }

        if (found == -1) {
            printf("\n❌ No student found with ID '%s'\n", id);
            printf("\nPress ENTER to return...");
            while (getchar() != '\n');
            return;
        }

        printf("\n=== RESULT ===\n");
        printf("\n┏━━━━━━━━━━━━┳━━━━━━━━━━━━━━━━━━━━━━┳━━━━━━━━━━━━━━┳━━━━━━┓\n");
        printf("┃ %-10s ┃ %-20s ┃ %-12s ┃ %-4s ┃\n",
           "ID", "Name", "D.O.B", "GPA");
        printf("┣━━━━━━━━━━━━╋━━━━━━━━━━━━━━━━━━━━━━╋━━━━━━━━━━━━━━╋━━━━━━┫\n");

        printf("┃ %-10s ┃ %-20s ┃ %02d/%02d/%04d   ┃ %.2f ┃\n",
               students[found].id,
               students[found].name,
               students[found].dob.date,
               students[found].dob.month,
               students[found].dob.year,
               students[found].gpa);

        printf("┗━━━━━━━━━━━━┻━━━━━━━━━━━━━━━━━━━━━━┻━━━━━━━━━━━━━━┻━━━━━━┛\n");

        printf("\nPress ENTER to return...");
        while (getchar() != '\n');
        return;
    }

    // ============ SEARCH BY NAME ============
    else if (choice == 2) {
        char key[50];

        printf("\nEnter name to search: ");
        fgets(key, sizeof(key), stdin);
        if (!strchr(key, '\n')) while (getchar() != '\n');
        key[strcspn(key, "\n")] = '\0';

        char keyLower[50];
        strcpy(keyLower, key);
        for (int j = 0; keyLower[j]; j++)
            keyLower[j] = tolower(keyLower[j]);

        int foundAny = 0;

        printf("\n=== RESULTS ===\n");
        printf("\n┏━━━━━━━━━━━━┳━━━━━━━━━━━━━━━━━━━━━━┳━━━━━━━━━━━━━━┳━━━━━━┓\n");
        printf("┃ %-10s ┃ %-20s ┃ %-12s ┃ %-4s ┃\n",
           "ID", "Name", "D.O.B", "GPA");
        printf("┣━━━━━━━━━━━━╋━━━━━━━━━━━━━━━━━━━━━━╋━━━━━━━━━━━━━━╋━━━━━━┫\n");

        for (int i = 0; i < studentCount; i++) {
            char nameLower[50];
            strcpy(nameLower, students[i].name);
            for (int j = 0; nameLower[j]; j++)
                nameLower[j] = tolower(nameLower[j]);

            if (strstr(nameLower, keyLower)) {
                foundAny = 1;

                printf("┃ %-10s ┃ %-20s ┃ %02d/%02d/%04d   ┃ %.2f ┃\n",
                       students[i].id,
                       students[i].name,
                       students[i].dob.date,
                       students[i].dob.month,
                       students[i].dob.year,
                       students[i].gpa);
            }
        }

        printf("┗━━━━━━━━━━━━┻━━━━━━━━━━━━━━━━━━━━━━┻━━━━━━━━━━━━━━┻━━━━━━┛\n");

        if (!foundAny) {
            printf("\n❌ No match for '%s'\n", key);
        }

        printf("\nPress ENTER to return...");
        while (getchar() != '\n');
    }
}

// =======================================================
// FEATURE 4: DELETE STUDENT
// =======================================================

void deleteStudent(void) {

    studentCount = loadStudentsIntoArray();

    if (studentCount == 0) {
        printf("\n⚠️  The student list is empty!\n");
        printf("\nPress ENTER to return...");
        while (getchar() != '\n');
        return;
    }

    char id[40];

    printf("Enter ID to delete: ");
    fgets(id, sizeof(id), stdin);
    if (!strchr(id, '\n')) while (getchar() != '\n');
    id[strcspn(id, "\n")] = '\0';

    int pos = -1;
    for (int i = 0; i < studentCount; i++) {
        if (strcmp(students[i].id, id) == 0) {
            pos = i;
            break;
        }
    }

    if (pos == -1) {
        printf("\n❌ No student found with ID '%s'\n", id);
        printf("\nPress ENTER to return...");
        while (getchar() != '\n');
        return;
    }

    // Show student
    printf("\nStudent found:\n");
    printf("\n┏━━━━━━━━━━━━┳━━━━━━━━━━━━━━━━━━━━━━┳━━━━━━━━━━━━━━┳━━━━━━┓\n");
    printf("┃ %-10s ┃ %-20s ┃ %-12s ┃ %-4s ┃\n",
           "ID", "Name", "D.O.B", "GPA");
    printf("┣━━━━━━━━━━━━╋━━━━━━━━━━━━━━━━━━━━━━╋━━━━━━━━━━━━━━╋━━━━━━┫\n");

    printf("┃ %-10s ┃ %-20s ┃ %02d/%02d/%04d   ┃ %.2f ┃\n",
           students[pos].id,
           students[pos].name,
           students[pos].dob.date,
           students[pos].dob.month,
           students[pos].dob.year,
           students[pos].gpa);

    printf("┗━━━━━━━━━━━━┻━━━━━━━━━━━━━━━━━━━━━━┻━━━━━━━━━━━━━━┻━━━━━━┛\n");

    int option;

    printf("\nAre you sure?\n1: Yes\n0: No\n");

    do {
        inputInt(&option, "👉 Choose: ");
        if (option != 0 && option != 1)
            printf("❌ Enter 1 or 0.\n");
    } while (option != 0 && option != 1);

    if (option == 0) {
        printf("\n❌ Delete cancelled.\n");
        printf("\nPress ENTER to return...");
        while (getchar() != '\n');
        return;
    }

    for (int i = pos; i < studentCount - 1; i++) {
        students[i] = students[i + 1];
    }
    studentCount--;

    rewriteFile();

    printf("\n✅ Student deleted successfully!\n");
    printf("\nPress ENTER to return...");
    while (getchar() != '\n');
}

// =======================================================
// FEATURE 5: EXPORT REPORT
// =======================================================

void exportReport(void) {
    studentCount = loadStudentsIntoArray();

    if (studentCount == 0) {
        printf("\n⚠️  Nothing to export.\n");
        printf("\nPress ENTER to return...");
        while (getchar() != '\n');
        return;
    }

    int option;

    printf("\n=== 📄 EXPORT REPORT ===\n");
    printf("1. Export ALL students\n");
    printf("2. Export selected students\n");

    do {
        inputInt(&option, "\n👉 Choose (1–2): ");
        if (option < 1 || option > 2)
            printf("❌ Invalid option.\n");
    } while (option < 1 || option > 2);

    // Auto-generate filename
    time_t t = time(NULL);
    struct tm *now = localtime(&t);

    char filename[100];
    sprintf(filename, "report_%04d%02d%02d_%02d%02d%02d.txt",
            now->tm_year + 1900,
            now->tm_mon + 1,
            now->tm_mday,
            now->tm_hour,
            now->tm_min,
            now->tm_sec);

    FILE *out = fopen(filename, "w");
    if (!out) {
        printf("❌ Could not create report file!\n");
        return;
    }

    // ---------------------------- OPTION 1 ----------------------------
    if (option == 1) {

        fprintf(out, "\n┏━━━━━━━━━━━━┳━━━━━━━━━━━━━━━━━━━━━━┳━━━━━━━━━━━━━━┳━━━━━━┓\n");
        fprintf(out, "┃ %-10s ┃ %-20s ┃ %-12s ┃ %-4s ┃\n",
               "ID", "Name", "D.O.B", "GPA");
        fprintf(out, "┣━━━━━━━━━━━━╋━━━━━━━━━━━━━━━━━━━━━━╋━━━━━━━━━━━━━━╋━━━━━━┫\n");

        for (int i = 0; i < studentCount; i++) {
            fprintf(out,
                "┃ %-10s ┃ %-20s ┃ %02d/%02d/%04d   ┃ %.2f ┃\n",
                students[i].id,
                students[i].name,
                students[i].dob.date,
                students[i].dob.month,
                students[i].dob.year,
                students[i].gpa);
        }

        fprintf(out, "┗━━━━━━━━━━━━┻━━━━━━━━━━━━━━━━━━━━━━┻━━━━━━━━━━━━━━┻━━━━━━┛\n");
        fclose(out);

        printf("\n✅ Exported ALL students.\n");
        printf("📄 Saved as: %s\n", filename);

        printf("\nPress ENTER to return...");
        while (getchar() != '\n');
        return;
    }

    // ---------------------------- OPTION 2 ----------------------------

    int k;
    do {
        inputInt(&k, "\nHow many students to export? ");
        if (k <= 0 || k > studentCount)
            printf("❌ Invalid number.\n");
    } while (k <= 0 || k > studentCount);

    Student selected[100];
    int count = 0;

    for (int i = 0; i < k; i++) {
        char id[40];
        printf("Enter ID %d: ", i + 1);
        fgets(id, sizeof(id), stdin);
        if (!strchr(id, '\n')) while (getchar() != '\n');
        id[strcspn(id, "\n")] = '\0';

        int found = -1;
        for (int j = 0; j < studentCount; j++) {
            if (strcmp(students[j].id, id) == 0) {
                found = j;
                break;
            }
        }

        if (found == -1) {
            printf("❌ ID not found.\n");
            i--;
            continue;
        }

        selected[count++] = students[found];
    }

    for (int i = 0; i < count; i++) {
        fprintf(out, "┃ %-10s ┃ %-20s ┃ %02d/%02d/%04d   ┃ %.2f ┃\n",
                selected[i].id,
                selected[i].name,
                selected[i].dob.date,
                selected[i].dob.month,
                selected[i].dob.year,
                selected[i].gpa);
    }

    fclose(out);

    printf("\n✅ Export success!\n📄 Saved as: %s\n", filename);

    printf("\nPress ENTER to return...");
    while (getchar() != '\n');
}

// =======================================================
// FEATURE 6: STATISTICS
// =======================================================

float getAverageGPA(void) {
    float sum = 0;
    for (int i = 0; i < studentCount; i++)
        sum += students[i].gpa;
    return sum / studentCount;
}

int getHighestGPAIndex(void) {
    int max = 0;
    for (int i = 1; i < studentCount; i++)
        if (students[i].gpa > students[max].gpa)
            max = i;
    return max;
}

int getLowestGPAIndex(void) {
    int min = 0;
    for (int i = 1; i < studentCount; i++)
        if (students[i].gpa < students[min].gpa)
            min = i;
    return min;
}

void showStatistics(void) {

    studentCount = loadStudentsIntoArray();

    if (studentCount == 0) {
        printf("\n⚠️  No students available.\n");
        printf("\nPress ENTER to return...");
        while (getchar() != '\n');
        return;
    }

    printf("\n=== 📈 STUDENT STATISTICS ===\n");

    printf("\n👥 Total students: %d\n", studentCount);

    float avg = getAverageGPA();
    printf("📊 Average GPA: %.2f\n", avg);

    int hi = getHighestGPAIndex();
    printf("\n🏆 Highest GPA: %.2f (Student: %s)\n",
           students[hi].gpa, students[hi].name);

    int lo = getLowestGPAIndex();
    printf("🐢 Lowest GPA: %.2f (Student: %s)\n",
           students[lo].gpa, students[lo].name);

    printf("\nPress ENTER to return...");
    while (getchar() != '\n');
}
