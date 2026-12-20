include <stdio.h>
#include <string.h>
#include "student.h"

/*
 * Find a student by ID.
 * Return the array index when found, or -1 when no matching ID exists.
 */
int findStudentIndexById(const Student students[], int count, int id)
{
    int i;

    for (i = 0; i < count; i++)
    {
        if (students[i].id == id)
        {
            return i;
        }
    }

    return -1;
}

/*
 * Add a new student to the array.
 * The count variable is passed by pointer because this function changes it.
 */
void addStudent(Student students[], int *count)
{
    Student newStudent;
    int existingIndex;

    printHeader("ADD NEW STUDENT");

    if (*count >= MAX_STUDENTS)
    {
        printf("Student storage is full. Maximum is %d.\n", MAX_STUDENTS);
        return;
    }

    newStudent.id = readInt("Enter student ID: ");

    existingIndex = findStudentIndexById(students, *count, newStudent.id);

    if (existingIndex != -1)
    {
        printf("A student with this ID already exists.\n");
        return;
    }

    readLine("Enter full name: ", newStudent.name, NAME_LENGTH);
    newStudent.age = readInt("Enter age: ");
    readLine("Enter course/branch: ", newStudent.course, COURSE_LENGTH);
    readLine("Enter email: ", newStudent.email, EMAIL_LENGTH);
    readLine("Enter phone number: ", newStudent.phone, PHONE_LENGTH);

    if (newStudent.age < 1 || newStudent.age > 120)
    {
        printf("Age must be between 1 and 120.\n");
        return;
    }
