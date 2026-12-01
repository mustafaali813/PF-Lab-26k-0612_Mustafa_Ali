#include <stdio.h>
#include <string.h>

int main() {
    FILE *fp, *fa, *ft;
    int id, total = 0, cancelled = 0, active = 0;
    char departure[50], arrival[50], status[20];

    fp = fopen("bookings.txt", "r");
    fa = fopen("cancelled_archive.txt", "a");
    ft = fopen("temp.txt", "w");

    if (fp == NULL || fa == NULL || ft == NULL) {
        printf("File error\n");
        return 1;
    }

    while (fscanf(fp, "%d %s %s %s", &id, departure,
                  arrival, status) == 4) {
        total++;

        if (strcmp(status, "CANCELLED") == 0) {
            fprintf(fa, "%d %s %s %s\n",
                    id, departure, arrival, status);
            cancelled++;
        } else {
            fprintf(ft, "%d %s %s %s\n",
                    id, departure, arrival, status);
            active++;
        }
    }

    fclose(fp);
    fclose(fa);
    fclose(ft);

    remove("bookings.txt");
    rename("temp.txt", "bookings.txt");

    printf("Total Bookings: %d\n", total);
    printf("Cancelled Transferred: %d\n", cancelled);
    printf("Remaining Active: %d\n", active);

    return 0;
}