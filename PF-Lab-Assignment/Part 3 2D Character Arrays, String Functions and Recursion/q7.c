#include <stdio.h>
#include <string.h>

int longestStreak(char str[], char ch, int i, int current, int best)
{
    if (str[i] == '\0')
        return best;

    if (str[i] == ch)
    {
        current++;

        if (current > best)
            best = current;
    }
    else
    {
        current = 0;
    }

    return longestStreak(str, ch, i + 1, current, best);
}

int main()
{
    char attendance[20][31];
    int n, days;

    printf("Enter number of students: ");
    scanf("%d", &n);

    printf("Enter number of working days: ");
    scanf("%d", &days);

    for (int i = 0; i < n; i++)
    {
        printf("Enter attendance for student %d: ", i + 1);
        scanf("%30s", attendance[i]);
    }

    for (int i = 0; i < n; i++)
    {
        int present = 0;

        for (int j = 0; j < days; j++)
        {
            if (attendance[i][j] == 'P')
                present++;
        }

        float percentage = (float)present / days * 100;

        int longestP = longestStreak(attendance[i], 'P', 0, 0, 0);
        int longestA = longestStreak(attendance[i], 'A', 0, 0, 0);

        printf("\nStudent %d:\n", i + 1);
        printf("Attendance: %.2f%%\n", percentage);
        printf("Longest Present Streak: %d\n", longestP);
        printf("Longest Absent Streak: %d\n", longestA);

        if (percentage >= 75 && longestA < 3)
            printf("Status: ELIGIBLE\n");
        else
            printf("Status: NOT ELIGIBLE\n");
    }

    return 0;
}