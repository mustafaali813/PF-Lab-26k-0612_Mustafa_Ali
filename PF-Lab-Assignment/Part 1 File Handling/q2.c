#include <stdio.h>

int main() {
    FILE *fp, *fs, *fo;
    int id[50], quantity[50], price[50];
    int sid, sold, n = 0;
    char name[50][50];
    float revenue = 0;
    int i, lowest = 0;

    fp = fopen("inventory.txt", "r");
    fs = fopen("sales.txt", "r");
    fo = fopen("updated_inventory.txt", "w");

    if (fp == NULL || fs == NULL || fo == NULL) {
        printf("File error\n");
        return 1;
    }

    while (fscanf(fp, "%d %s %d %d", &id[n], name[n],
                  &quantity[n], &price[n]) == 4)
        n++;

    while (fscanf(fs, "%d %d", &sid, &sold) == 2) { 
        for (i = 0; i < n; i++) {
            if (id[i] == sid) {
                if (sold <= quantity[i]) {
                    quantity[i] -= sold;
                    revenue += sold * price[i];
                } else {
                    printf("Insufficient stock for %s\n", name[i]);
                }
                break;
            }
        }
    }

    for (i = 0; i < n; i++) {
        fprintf(fo, "%d %s %d %d\n", id[i], name[i],
                quantity[i], price[i]);

        if (quantity[i] < quantity[lowest])
            lowest = i;
    }

    printf("Total Sales Revenue: %.2f\n", revenue);

    if (n > 0)
        printf("Lowest Stock Product: %s (%d)\n",
               name[lowest], quantity[lowest]);

    fclose(fp);
    fclose(fs);
    fclose(fo);

    return 0;
}