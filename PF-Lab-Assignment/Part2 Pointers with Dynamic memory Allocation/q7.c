#include <stdio.h>
#include <stdlib.h>

int main() {
    int n, i, count = 0, highestRide = 0;
    float *fares, *earnings, *selected;
    float commission = 0, totalEarnings = 0;
    float highest = 0, threshold;

    printf("Enter number of completed rides: ");
    scanf("%d", &n);

    fares = malloc(n * sizeof(float));

    if (fares == NULL)
        return 1;

    earnings = malloc(n * sizeof(float));

    if (earnings == NULL) {
        free(fares);
        return 1;
    }

    for (i = 0; i < n; i++) {
        printf("Enter fare for ride %d: ", i + 1);
        scanf("%f", fares + i);

        *(earnings + i) = *(fares + i) * 0.90;

        commission += *(fares + i) * 0.10;
        totalEarnings += *(earnings + i);

        if (*(earnings + i) > highest) {
            highest = *(earnings + i);
            highestRide = i + 1;
        }
    }

    printf("Total Company Commission: %.2f\n", commission);
    printf("Total Driver Earnings: %.2f\n", totalEarnings);
    printf("Highest Earning Ride: %d\n", highestRide);

    printf("Enter minimum earning threshold: ");
    scanf("%f", &threshold);

    for (i = 0; i < n; i++) {
        if (*(earnings + i) >= threshold)
            count++;
    }

    if (count > 0) {
        selected = malloc(count * sizeof(float));

        if (selected == NULL) {
            free(fares);
            free(earnings);
            return 1;
        }

        count = 0;

        for (i = 0; i < n; i++) {
            if (*(earnings + i) >= threshold) {
                *(selected + count) = *(earnings + i);
                count++;
            }
        }

        printf("Selected Earnings:\n");

        for (i = 0; i < count; i++)
            printf("%.2f\n", *(selected + i));

        free(selected);
    } else {
        printf("NO QUALIFYING RIDES\n");
    }

    free(fares);
    free(earnings);

    return 0;
}