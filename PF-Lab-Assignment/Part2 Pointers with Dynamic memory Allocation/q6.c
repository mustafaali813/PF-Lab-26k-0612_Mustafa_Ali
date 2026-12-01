#include <stdio.h>
#include <stdlib.h>

int main() {
    int n, i, highest = 0, count = 0;
    int *scores;
    float *normalized, sum = 0;

    printf("Enter number of students: ");
    scanf("%d", &n);

    scores = malloc(n * sizeof(int));

    if (scores == NULL)
        return 1;

    for (i = 0; i < n; i++) {
        printf("Enter raw score: ");
        scanf("%d", scores + i);

        if (*(scores + i) > highest)
            highest = *(scores + i);
    }

    normalized = malloc(n * sizeof(float));

    if (normalized == NULL) {
        free(scores);
        return 1;
    }

    for (i = 0; i < n; i++) {
        if (highest == 0)
            *(normalized + i) = 0;
        else
            *(normalized + i) =
                ((float)*(scores + i) / highest) * 100;

        printf("Student %d: Raw = %d, Normalized = %.2f\n",
               i + 1, *(scores + i), *(normalized + i));

        sum += *(normalized + i);

        if (*(normalized + i) >= 60)
            count++;
    }

    printf("Students with normalized score at least 60: %d\n",
           count);

    printf("Average Normalized Score: %.2f\n", sum / n);

    free(scores);
    free(normalized);

    return 0;
}