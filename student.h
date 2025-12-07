#ifndef STUDENT_H
#define STUDENT_H

#define MAX_STUDENTS        1000
#define MAX_NAME_LENGTH     50

typedef struct {
    int date;
    int month;
    int year;
} DMY;

typedef struct {
    char id[37];
    char name[MAX_NAME_LENGTH];
    DMY dob;
    float gpa;
} Student;

extern Student students[MAX_STUDENTS];
extern int studentCount;

#endif
