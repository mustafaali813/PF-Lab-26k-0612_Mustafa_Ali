
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int matchAt(char message[], char keyword[], int i)
{
    if (keyword[i] == '\0')
        return 1;

    if (message[i] == '\0' || message[i] != keyword[i])
        return 0;

    return matchAt(message, keyword, i + 1);
}

int countKeyword(char message[], char keyword[], int pos)
{
    if (message[pos] == '\0')
        return 0;

    int len = strlen(keyword);

    int leftBoundary = (pos == 0 || !isalnum(message[pos - 1]));

    int rightBoundary =
        (message[pos + len] == '\0' ||
         !isalnum(message[pos + len]));

    int found = 0;

    if (leftBoundary && rightBoundary && matchAt(message + pos, keyword, 0))
        found = 1;

    return found + countKeyword(message, keyword, pos + 1);
}

int main()
{
    int N, i, j;
    int scores[10];
    int highPriority = 0;
    int highestScore = -1;
    int highestIndex = 0;

    char feedback[10][100];
    char keywords[3][10] = {"late", "broken", "refund"};

    printf("Enter number of feedback messages (maximum 10): ");
    scanf("%d", &N);

    if (N < 1 || N > 10)
    {
        printf("Invalid number of messages.\n");
        return 0;
    }

    getchar();

    for (i = 0; i < N; i++)
    {
        printf("Enter feedback %d: ", i + 1);

        fgets(feedback[i], 100, stdin);

        feedback[i][strcspn(feedback[i], "\n")] = '\0';

        for (j = 0; feedback[i][j] != '\0'; j++)
        {
            feedback[i][j] = tolower((unsigned char)feedback[i][j]);
        }
    }

    printf("\nFeedback Analysis:\n");

    for (i = 0; i < N; i++)
    {
        scores[i] = 0;

        for (j = 0; j < 3; j++)
        {
            scores[i] += countKeyword(feedback[i], keywords[j], 0);
        }

        if (scores[i] >= 2)
        {
            printf("Feedback %d: %d points - HIGH PRIORITY\n",
                   i + 1, scores[i]);
            highPriority++;
        }
        else
        {
            printf("Feedback %d: %d points - NORMAL\n",
                   i + 1, scores[i]);
        }

        if (scores[i] > highestScore)
        {
            highestScore = scores[i];
            highestIndex = i;
        }
    }

    printf("\nTotal HIGH PRIORITY messages: %d\n", highPriority);

    printf("Highest complaint score: Feedback %d (%d points)\n",
           highestIndex + 1, highestScore);

    printf("Message: %s\n", feedback[highestIndex]);

    return 0;
}
