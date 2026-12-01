#include <stdio.h>

int main() {
    FILE *fp, *fo;
    int n, i, id, quantity, price;
    int totalOrders = 0, highestID = 0;
    int highestBill = 0, bill;
    float revenue = 0;
    char item[50];

    fp = fopen("orders.txt", "a");

    if (fp == NULL) {
        printf("File error\n");
        return 1;
    }

    printf("Enter number of new orders: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Enter Order ID, Item, Quantity, Unit Price: ");
        scanf("%d %s %d %d", &id, item, &quantity, &price);

        fprintf(fp, "%d %s %d %d\n",
                id, item, quantity, price);
    }

    fclose(fp);

    fp = fopen("orders.txt", "r");
    fo = fopen("daily_sales.txt", "w");

    if (fp == NULL || fo == NULL) {
        printf("File error\n");
        return 1;
    }

    while (fscanf(fp, "%d %s %d %d", &id, item,
                  &quantity, &price) == 4) {
        bill = quantity * price;

        fprintf(fo, "%d %s %d\n", id, item, bill);

        totalOrders++;
        revenue += bill;

        if (bill > highestBill) {
            highestBill = bill;
            highestID = id;
        }
    }

    printf("Total Orders: %d\n", totalOrders);
    printf("Total Revenue: %.2f\n", revenue);

    if (totalOrders > 0) {
        printf("Average Order Value: %.2f\n",
               revenue / totalOrders);
        printf("Highest Bill Order ID: %d\n", highestID);
    }

    fclose(fp);
    fclose(fo);

    return 0;
}