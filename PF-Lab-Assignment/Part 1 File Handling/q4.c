#include <stdio.h>

int main() {
    FILE *fp, *fo;
    int id, due, returned, late, fine;
    int total = 0, lateCount = 0, totalFine = 0;
    int highestFine = 0, highestID = 0;
    char title[50];

    fp = fopen("book_returns.txt", "r");
    fo = fopen("fine_report.txt", "w");

    if (fp == NULL || fo == NULL) {
        printf("File error\n");
        return 1;
    }

    while (fscanf(fp, "%d %s %d %d", &id, title,
                  &due, &returned) == 4) {
        total++;

        late = returned - due;

        if (late > 0) {
            fine = late * 20;

            fprintf(fo, "%d %s %d %d\n",
                    id, title, late, fine);

            lateCount++;
            totalFine += fine;

            if (fine > highestFine) {
                highestFine = fine;
                highestID = id;
            }
        }
    }

    printf("Total Books: %d\n", total);
    printf("Late Returns: %d\n", lateCount);
    printf("Total Fine: Rs. %d\n", totalFine);
    printf("Highest Fine Book ID: %d\n", highestID);

    fclose(fp);
    fclose(fo);

    return 0;
}