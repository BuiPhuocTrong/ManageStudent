#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

#include "menu.h"
#include "validation.h"
#include "features.h"
#include "fileio.h"
#include "student.h"
#ifdef _WIN32
    #define CLEAR "cls"
#else
    #define CLEAR "clear"
#endif

void printMenu(void) {
    system(CLEAR);
    printf("╔═══════════════════════════════════════════╗\n");
    printf("║   STUDENT MANAGEMENT SYSTEM v1.0          ║\n");
    printf("╚═══════════════════════════════════════════╝\n\n");

    printf("┌───────────────────────────────────────────┐\n");
    printf("│           📋 MAIN MENU                    │\n");
    printf("├───────────────────────────────────────────┤\n");
    printf("│  1. ➕ Add Student                        │\n");
    printf("│  2. 📊 Display All Students               │\n");
    printf("│  3. 🔍 Search Student                     │\n");
    printf("│  4. 🗑️  Delete Student                    │\n");
    printf("│  5. 📄 Export Report to TXT               │\n");
    printf("│  6. 📈 Statistics                         │\n");
    printf("│  7. 🚪 Exit                               │\n");
    printf("└───────────────────────────────────────────┘\n\n");
}

void loopMenu(void) {
    int choice;

    while (1) {
        printMenu();

        do {
            inputInt(&choice, "👉 Choose an option (1-7): ");
            if (choice < 1 || choice > 7) {
                printf("❌ Invalid choice! Please enter 1–7.\n");
            }
        } while (choice < 1 || choice > 7);

        system(CLEAR);

        switch (choice) {
            case 1:
                printf("=== ➕ ADD STUDENT ===\n");
                addStudent();
                break;

            case 2:
                printf("=== 📊 DISPLAY STUDENTS ===\n");
                displayStudents();
                break;

            case 3:
                printf("=== 🔍 SEARCH STUDENT ===\n");
                searchStudent();
                break;

            case 4:
                printf("=== 🗑️ DELETE STUDENT ===\n");
                deleteStudent();
                break;

            case 5:
                printf("=== 📄 EXPORT REPORT ===\n");
                exportReport();
                break;

            case 6:
                printf("=== 📈 STATISTICS ===\n");
                showStatistics();
                break;

            case 7:
                printf("Exiting program... 👋\n");
                return;

            default:
                printf("❌ Invalid choice! Please enter 1–7.\n");
        }
    }
}
