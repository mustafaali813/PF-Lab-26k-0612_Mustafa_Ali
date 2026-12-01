#include <stdio.h>
#include <string.h>

struct Ticket {
    int number;
    char classType[20];
    float fare;
};

struct Baggage {
    int bags, weight;
};

struct Passenger {
    char name[50];
    struct Ticket ticket;
    struct Baggage baggage;
    int allowance, excess;
    float extra, finalAmount;
};

int main() {
    struct Passenger p[20];
    int n, highest = -1;
    float revenue = 0;

    printf("Enter number of passengers: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Enter Name, Ticket Number, Class Type, Fare, Bags, weight: ");
        scanf("%49s %d %19s %f %d %d",
              p[i].name, &p[i].ticket.number,
              p[i].ticket.classType, &p[i].ticket.fare,
              &p[i].baggage.bags, &p[i].baggage.weight);

        if (strcmp(p[i].ticket.classType, "Economy") == 0)
            p[i].allowance = 20;
        else if (strcmp(p[i].ticket.classType, "Business") == 0)
            p[i].allowance = 30;
        else
            p[i].allowance = 40;

        p[i].excess = p[i].baggage.weight - p[i].allowance;

        if (p[i].excess < 0)
            p[i].excess = 0;

        p[i].extra = p[i].excess * 1500;
        p[i].finalAmount = p[i].ticket.fare + p[i].extra;

        revenue += p[i].extra;

        if (highest == -1 ||
            p[i].excess > p[highest].excess)
            highest = i;
    }

    for (int i = 0; i < n; i++)
        printf("Ticket %d Weight %d Excess Charge %.2f Final %.2f\n",
               p[i].ticket.number, p[i].baggage.weight,
               p[i].extra, p[i].finalAmount);

    if (p[highest].excess == 0)
        printf("NO EXCESS BAGGAGE\n");
    else
        printf("Highest Excess: %s (%d kg)\n",
               p[highest].name, p[highest].excess);

    printf("Additional Baggage Revenue: Rs. %.2f\n", revenue);

    return 0;
}