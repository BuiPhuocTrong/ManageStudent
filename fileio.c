#include <stdio.h>
#include "student.h"

#define DATA_FILE "students.dat"

int loadStudentsIntoArray(void) {
    FILE *f = fopen(DATA_FILE, "rb");
    if (!f) {
        studentCount = 0;
        return 0;
    }

    size_t readCount = fread(students, sizeof(Student), MAX_STUDENTS, f);
    studentCount = (int)readCount;
    fclose(f);

    return studentCount;
}

void rewriteFile(void) {
    FILE *f = fopen(DATA_FILE, "wb");
    if (!f) return;
    fwrite(students, sizeof(Student), studentCount, f);
    fclose(f);
}
