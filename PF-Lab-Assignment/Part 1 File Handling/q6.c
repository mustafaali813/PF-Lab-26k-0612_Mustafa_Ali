#include <stdio.h>
#include <string.h>

int main() {
    FILE *fp, *fo;
    char username[50], status[20];
    char users[50][50];
    int failures[50] = {0};
    int n = 0, i, found;
    int success = 0, failed = 0;
    int highest = 0, highestIndex = 0;

    fp = fopen("login_logs.txt", "r");
    fo = fopen("suspicious_users.txt", "w");

    if (fp == NULL || fo == NULL) {
        printf("File error\n");
        return 1;
    }

    while (fscanf(fp, "%s %s", username, status) == 2) {
        found = 0;

        for (i = 0; i < n; i++) {
            if (strcmp(users[i], username) == 0) {
                found = 1;
                break;
            }
        }

        if (!found) {
            strcpy(users[n], username);
            i = n;
            n++;
        }

        if (strcmp(status, "FAIL") == 0) {
            failures[i]++;
            failed++;
        } else {
            success++;
        }
    }

    for (i = 0; i < n; i++) {
        if (failures[i] >= 3)
            fprintf(fo, "%s %d\n", users[i], failures[i]);

        if (failures[i] > highest) {
            highest = failures[i];
            highestIndex = i;
        }
    }

    printf("Unique Users: %d\n", n);
    printf("Successful Logins: %d\n", success);
    printf("Failed Logins: %d\n", failed);

    if (n > 0)
        printf("Highest Failed Attempts: %s (%d)\n",
               users[highestIndex], highest);

    fclose(fp);
    fclose(fo);

    return 0;
}