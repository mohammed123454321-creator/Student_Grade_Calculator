

#include <stdio.h>

float readMark(int number);
char findGrade(float average);

int main()
{
    char names[10][20];              /* 10 names, each up to 19 letters */
    float mark1[10], mark2[10], mark3[10], average[10];
    char grade[10];
    char answer;
    int count = 0;                   /* number of saved students */
    int passed = 0, failed = 0;
    float total = 0, classAverage;
    int i;

    printf("GRADE RULES\n");
    printf("A: 85 to 100    B: 70 to below 85\n");
    printf("C: 50 to below 70    F: below 50\n");

    do
    {
        printf("\nEnter student name: ");
        scanf("%s", names[count]);

        mark1[count] = readMark(1);
        mark2[count] = readMark(2);
        mark3[count] = readMark(3);

        average[count] = (mark1[count] + mark2[count] + mark3[count]) / 3.0;
        grade[count] = findGrade(average[count]);

        printf("Average: %.2f\n", average[count]);
        printf("Grade: %c\n", grade[count]);

        if (grade[count] != 'F')
        {
            printf("Result: PASS\n");
            passed++;
        }
        else
        {
            printf("Result: FAIL\n");
            failed++;
        }

        total = total + average[count];
        count++;

        /* stop after 10 students without asking */
        if (count == 10)
            break;

        /* ask until the user enters Y or N */
        do
        {
            printf("Add another student? (Y/N): ");
            fflush(stdin);
            scanf(" %c", &answer);

            if (answer != 'Y' && answer != 'y' && answer != 'N' && answer != 'n')
                printf("Invalid answer. Enter Y or N.\n");

        } while (answer != 'Y' && answer != 'y' && answer != 'N' && answer != 'n');

    } while (answer == 'Y' || answer == 'y');

    classAverage = total / count;

    printf("\nFINAL SUMMARY\n");
    printf("Students: %d\n", count);
    printf("Passed: %d\n", passed);
    printf("Failed: %d\n", failed);
    printf("Class average: %.2f\n", classAverage);

    printf("\nSTUDENT LIST\n");
    printf("%-20s %-8s %-8s %-8s %-8s %-6s %s\n",
           "Name", "Mark1", "Mark2", "Mark3", "Average", "Grade", "Result");

    for (i = 0; i < count; i++)
    {
        printf("%-20s %-8.2f %-8.2f %-8.2f %-8.2f %-6c ",
               names[i], mark1[i], mark2[i], mark3[i], average[i], grade[i]);

        if (grade[i] != 'F')
            printf("PASS\n");
        else
            printf("FAIL\n");
    }

    return 0;
}

/* reads one mark and repeats if it is not from 0 to 100 */
float readMark(int number)
{
    float mark;

    printf("Enter mark %d (0-100): ", number);
    scanf("%f", &mark);

    while (mark < 0 || mark > 100)
    {
        printf("Invalid mark. Enter a number from 0 to 100.\n");
        printf("Enter mark %d (0-100): ", number);
        scanf("%f", &mark);
    }

    return mark;
}

/* returns the letter grade for the average */
char findGrade(float average)
{
    /* float is not exact, so an average that should be 85 can be
       stored as 84.999999. That is why we compare with 84.9999 */
    if (average >= 84.9999)
        return 'A';
    else if (average >= 69.9999)
        return 'B';
    else if (average >= 49.9999)
        return 'C';
    else
        return 'F';
}
