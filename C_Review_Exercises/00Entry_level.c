
/* Student Manager */

#include <stdio.h>

#define MAX_STUDENTS 100
#define NAME_LENGTH 20

double calculateAverage(double scores[], int count);

int findMaxIndex(double scores[], int count);

int findMinIndex(double scores[], int count);

void getGrade(double score, char *grade);

int compareString(const char *str1, const char *str2);

int searchStudent(char names[][NAME_LENGTH + 1], int count, const char *target);

void displayStatistics(char names[][NAME_LENGTH + 1], double scores[], int count);

void displayStudents(char names[][NAME_LENGTH + 1], double scores[], int count);


int main(void)
{
    printf("Student Score Manager\n");

    int count;

    char names[MAX_STUDENTS][NAME_LENGTH + 1];

    double scores[MAX_STUDENTS];

    printf("Please enter the number of students: ");
    scanf("%d", &count);

    if (count < 1 || count > MAX_STUDENTS)
    {
        printf("Invalid student count!\n");
        return 1;
    }

    for (int i = 0; i < count; i++)
    {
        printf("Enter student %d name and score: ", i + 1);

        scanf("%20s %lf", names[i], &scores[i]);
    }

     // Menu System

    int choice;

    do
    {
        printf("\n========== Student Manager ==========\n");
        printf("1. Search Student\n");
        printf("2. Display All Students\n");
        printf("3. Display Statistics\n");
        printf("0. Exit\n");
        printf("Please enter your choice: ");

        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
            {
                char target[NAME_LENGTH + 1];

                printf("Enter student name to search: ");
                scanf("%20s", target);

                int searchIndex = searchStudent(names, count, target);

                if (searchIndex != -1)
                {
                    char grade;

                    getGrade(scores[searchIndex], &grade);

                    printf("\nStudent Found!\n");
                    printf("Name: %s\n", names[searchIndex]);
                    printf("Score: %.2f\n", scores[searchIndex]);
                    printf("Grade: %c\n", grade);
                }
                else
                {
                    printf("Student Not Found!\n");
                }

                break;
            }

            case 2:
            {
                displayStudents(names, scores, count);

                break;
            }

            case 3:
            {
                displayStatistics(names, scores, count);

                break;
            }

            case 0:
            {
                printf("Program Exit.\n");

                break;
            }

            default:
            {
                printf("Invalid Choice!\n");

                break;
            }
        }

    } while (choice != 0);

    return 0;
}


// Calculate Average Score

double calculateAverage(double scores[], int count)
{
    double sum = 0.0;

    for (int i = 0; i < count; i++)
    {
        sum += scores[i];
    }

    return sum / count;
}


// Find Highest Score

int findMaxIndex(double scores[], int count)
{
    int maxIndex = 0;

    for (int i = 1; i < count; i++)
    {
        if (scores[i] > scores[maxIndex])
        {
            maxIndex = i;
        }
    }

    return maxIndex;
}


// Find Lowest Score

int findMinIndex(double scores[], int count)
{
    int minIndex = 0;

    for (int i = 1; i < count; i++)
    {
        if (scores[i] < scores[minIndex])
        {
            minIndex = i;
        }
    }

    return minIndex;
}


// Get Grade

void getGrade(double score, char *grade)
{
    if (score >= 90)
    {
        *grade = 'A';
    }
    else if (score >= 80)
    {
        *grade = 'B';
    }
    else if (score >= 70)
    {
        *grade = 'C';
    }
    else if (score >= 60)
    {
        *grade = 'D';
    }
    else
    {
        *grade = 'F';
    }
}


// Compare Two Strings

int compareString(const char *str1, const char *str2)
{
    while (*str1 != '\0' && *str2 != '\0')
    {
        if (*str1 != *str2)
        {
            return 1;
        }

        str1++;
        str2++;
    }

    if (*str1 == '\0' && *str2 == '\0')
    {
        return 0;
    }

    return 1;
}


// Search Student

int searchStudent(char names[][NAME_LENGTH + 1], int count, const char *target)
{
    for (int i = 0; i < count; i++)
    {
        if (compareString(names[i], target) == 0)
        {
            return i;
        }
    }

    return -1;
}


// Display Statistics

void displayStatistics(char names[][NAME_LENGTH + 1], double scores[], int count)
{
    double average = calculateAverage(scores, count);

    int maxIndex = findMaxIndex(scores, count);

    int minIndex = findMinIndex(scores, count);

    int passCount = 0;

    int failCount = 0;

    for (int i = 0; i < count; i++)
    {
        if (scores[i] >= 60)
        {
            passCount++;
        }
        else
        {
            failCount++;
        }
    }

    printf("\n========== Statistics ==========\n");

    printf("Average Score: %.2f\n", average);

    printf("Highest Score: %.2f (%s)\n",
            scores[maxIndex], names[maxIndex]);

    printf("Lowest Score: %.2f (%s)\n",
            scores[minIndex], names[minIndex]);

    printf("Passed Students: %d\n", passCount);

    printf("Failed Students: %d\n", failCount);
}


// Display All Students

void displayStudents(char names[][NAME_LENGTH + 1], double scores[], int count)
{
    printf("\n========== Student List ==========\n");

    printf("%-5s %-20s %-10s %-5s\n",
            "No.", "Name", "Score", "Grade");

    for (int i = 0; i < count; i++)
    {
        char grade;

        getGrade(scores[i], &grade);

        printf("%-5d %-20s %-10.2f %-5c\n",
                i + 1, names[i], scores[i], grade);
    }
}
