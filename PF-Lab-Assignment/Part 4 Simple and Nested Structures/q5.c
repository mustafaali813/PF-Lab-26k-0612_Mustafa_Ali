#include <stdio.h>
#include <string.h>
#include <time.h>

struct Date {
    int day, month, year;
};

struct Medicine {
    int id, quantity;
    char name[40];
    float price;
    struct Date manufacturing, expiry;
    int status;
};

time_t convertDate(struct Date d) {
    struct tm t = {0};

    t.tm_mday = d.day;
    t.tm_mon = d.month - 1;
    t.tm_year = d.year - 1900;

    return mktime(&t);
}

int main() {
    struct Medicine m[20];
    struct Date current = {15, 12, 2026};
    time_t today = convertDate(current);
    time_t limit = today + 30 * 24 * 60 * 60;

    int n, soon = 0, highest = -1;
    float expiredValue = 0;

    printf("Enter number of medicines: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Enter ID, Name, Quantity, Price: ");
        scanf("%d %39s %d %f",
              &m[i].id, m[i].name,
              &m[i].quantity, &m[i].price);
        printf("ENter Manufacturing Day, Month, Year: ");

        scanf("%d %d %d",
              &m[i].manufacturing.day,
              &m[i].manufacturing.month,
              &m[i].manufacturing.year);
        printf("Enter Expiry Day, Month, Year: ");

        scanf("%d %d %d",
              &m[i].expiry.day,
              &m[i].expiry.month,
              &m[i].expiry.year);

        time_t expiry = convertDate(m[i].expiry);

        if (expiry < today)
            m[i].status = 1;
        else if (expiry <= limit)
            m[i].status = 2;
        else
            m[i].status = 3;

        if (m[i].status == 1) {
            expiredValue += m[i].quantity * m[i].price;

            if (highest == -1 ||
                m[i].quantity * m[i].price >
                m[highest].quantity * m[highest].price)
                highest = i;
        }

        if (m[i].status == 2)
            soon++;
    }

    for (int i = 0; i < n; i++) {
        printf("%s: ", m[i].name);

        if (m[i].status == 1)
            printf("EXPIRED\n");
        else if (m[i].status == 2)
            printf("EXPIRING SOON\n");
        else
            printf("SAFE\n");
    }

    if (highest == -1)
        printf("NO EXPIRED STOCK\n");
    else
        printf("Highest Expired Stock Value: %s\n",
               m[highest].name);

    printf("Total Expired Stock Value: Rs. %.2f\n", expiredValue);
    printf("Medicines Expiring Soon: %d\n", soon);

    return 0;
}