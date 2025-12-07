#ifndef VALIDATION_H
#define VALIDATION_H

#include "student.h"

int isInteger(const char *s);
void inputInt(int *target, const char *prompt);

int isFloat(const char *str);
void inputFloat(float *target, const char *prompt);

int validateGPA(float gpa);
int isLeapYear(int year);
int validateDate(DMY dob);
int validateName(char name[]);
int validateID(char id[]);

#endif
