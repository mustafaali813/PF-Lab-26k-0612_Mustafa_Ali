#include <stdio.h>

int main() {
    FILE *ft, *fl, *fo;
    int roll[50], theory[50], lab[50];
    int r, marks, n = 0;
    int i, total, pass = 0, fail = 0;
    int highest = -1, highestRoll = 0;

    ft = fopen("theory.txt", "r");
    fl = fopen("lab.txt", "r");
    fo = fopen("final_results.txt", "w");

    if (ft == NULL || fl == NULL || fo == NULL) {
        printf("File error\n");
        return 1;
    }

    while (fscanf(ft, "%d %d", &roll[n], &theory[n]) == 2)
        n++;

    while (fscanf(fl, "%d %d", &r, &marks) == 2) {
        for (i = 0; i < n; i++) {
            if (roll[i] == r) {
                lab[i] = marks;
                break;
            }
        }
    }

    for (i = 0; i < n; i++) {
        total = theory[i] + lab[i];

        if (theory[i] >= 20 && lab[i] >= 10 && total >= 40) {
            fprintf(fo, "%d %d %d %d PASS\n",
                    roll[i], theory[i], lab[i], total);
            pass++;
        } else {
            fprintf(fo, "%d %d %d %d FAIL\n",
                    roll[i], theory[i], lab[i], total);
            fail++;
        }

        if (total > highest) {
            highest = total;
            highestRoll = roll[i];
        }
    }

    printf("Passed: %d\n", pass);
    printf("Failed: %d\n", fail);
    printf("Highest Marks Roll Number: %d\n", highestRoll);

    fclose(ft);
    fclose(fl);
    fclose(fo);

    return 0;
}