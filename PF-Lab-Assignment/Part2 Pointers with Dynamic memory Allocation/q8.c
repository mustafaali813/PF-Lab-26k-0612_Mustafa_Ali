#include <stdio.h>
#include <stdlib.h>

int packages(int members) {
    if (members <= 3)
        return 2;
    else if (members <= 6)
        return 4;
    else
        return 6;
}

int main() {
    int n, extra, i, total = 0;
    int *members, *food;

    printf("Enter number of registered families: ");
    scanf("%d", &n);

    members = malloc(n * sizeof(int));
    food = malloc(n * sizeof(int));

    if (members == NULL || food == NULL) {
        free(members);
        free(food);
        return 1;
    }

    for (i = 0; i < n; i++) {
        printf("Enter members in family %d: ", i + 1);
        scanf("%d", members + i);

        *(food + i) = packages(*(members + i));
        total += *(food + i);
    }

    printf("Total Required Packages: %d\n", total);

    printf("Enter number of new families: ");
    scanf("%d", &extra);

    members = realloc(members, (n + extra) * sizeof(int));
    food = realloc(food, (n + extra) * sizeof(int));

    if (members == NULL || food == NULL)
        return 1;

    for (i = n; i < n + extra; i++) {
        printf("Enter members in family %d: ", i + 1);
        scanf("%d", members + i);

        *(food + i) = packages(*(members + i));
        total += *(food + i);
    }

    n += extra;

    printf("Updated Total Required Packages: %d\n", total);

    free(members);
    free(food);

    return 0;
}