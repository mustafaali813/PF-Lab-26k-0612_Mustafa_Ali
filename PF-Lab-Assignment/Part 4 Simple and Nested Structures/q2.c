#include<stdio.h>
struct Product{
    int ProductID;
    char Name[50];
    float price;
    int availableStock;
    int requestedQuantity;
};
struct Order{
    int CustomerID;
    char CustomerName[50];
    struct Product products[3];
};
int main(){
    struct Order orders[10];
    float discount,payable,revenue, subtotal;
    int confirmOrder =0, rejected;
    float highestAmount =-1;
    int n, highestCustomerID;
    printf("Enter the number of orders max(10): ");
    scanf("%d", &n);
    if(n<1 || n>10){
        printf("Invalid Input! Order number must be upto 10..");
        return 1;
    }
    for(int i =0; i<n; i++){
        printf("Enter details of Order %d:\n", n+1);
        printf("Customer ID: ");
        scanf("%d", &orders[i].CustomerID);
        printf("Customer Name: ");
        scanf("%49s", orders[i].CustomerName);
        for(int j =0; j<3; j++){
            printf("Product %d\n", j+1);
            printf("Product ID: ");
            scanf("%d", &orders[i].products[j].ProductID);
            printf("Product Name: ");
            scanf("%49s", orders[i].products[j].Name);
            printf("Price: ");
            scanf("%f", &orders[i].products[j].price);
            printf("Available Stock: ");
            scanf("%d", &orders[i].products[j].availableStock);
            printf("Requested Quantity: ");
            scanf("%d", &orders[i].products[j].requestedQuantity);
        }
    }
    printf("===Order Summary===\n");
    for(int i =0; i<n; i++){
        discount =0;
        payable =0;
        subtotal = 0;
        revenue = 0;
        for(int j =0; j<3; j++){
            if(orders[i].products[j].requestedQuantity > orders[i].products[j].availableStock){
                rejected = 1;
            }
        }
        if(rejected == 1){
            printf("\nCustomer ID: %d\n", orders[i].CustomerID);
            printf("Customer Name: %s\n", orders[i].CustomerName);
            printf("Status : Rejected\n");
            printf("Final Payable: Rs. 0.00\n");
        }
        else{
            for(int j = 0; j<3; j++){
                subtotal += orders[i].products[j].price * orders[i].products[j].requestedQuantity;
            }
            if(subtotal>10000){
                discount = subtotal * 0.10;
            }
            payable = subtotal - discount;
            revenue += payable;
            confirmOrder++;
        }
        if(payable > highestAmount){
            highestAmount = payable;
            highestCustomerID = orders[i].CustomerID;
        }
        printf("\nCustomer ID: %d\n", orders[i].CustomerID);
        printf("Customer Name: %s\n", orders[i].CustomerName);
        printf("Status: CONFIRMED\n");
        printf("Subtotal: Rs. %.2f\n", subtotal);
        printf("Discount: Rs. %.2f\n", discount);
        printf("Final Payable: Rs. %.2f\n", payable);
    }
     printf("\n========== FINAL REPORT ==========\n");

    printf("Total Revenue: Rs. %.2f\n", revenue);

    if (confirmOrder > 0)
    {
        printf("Customer ID with Highest Confirmed Order: %d\n",
               highestCustomerID);

        printf("Highest Confirmed Order Amount: Rs. %.2f\n",
               highestAmount);
    }
    else
    {
        printf("No confirmed orders.\n");
    }
    return 0;
}