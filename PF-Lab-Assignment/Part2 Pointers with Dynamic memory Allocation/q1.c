#include<stdio.h>
#include<stdlib.h>
int main(){
    int n,pos;
    printf("Enter the number of Products: ");
    scanf("%d", &n);
    float *p,total=0,discount=0, payable=0, expensive =0;
    p = (float*)calloc(n, sizeof(float));
    if(p==NULL){
        printf("Memory Allocation Failed!\n");
        free(p);
        return 1;
    }
    for(int i=0; i<n; i++){
        printf("Enter the price of Product %d:", i+1);
        scanf("%f", p+i);
    }
    for(int i=0; i<n;i++){
        total += *(p+i);
        if(*(p+i)>2000){
            discount += *(p+i) * 0.15;
        }
        if(*(p+i)>expensive){
            expensive = *(p+i);
        }
    }
    payable = total-discount;
    printf("Original Total Price: %f\n", total);
    printf("Total Discount: %f\n", discount);
    printf("Final Payable Amount: %f\n", payable);
    printf("Most Expensive product price: %f\n", expensive);
    if(n>1){
        printf("Enter the position of the product to be removed (1-%d): ",n);
        scanf("%d", &pos);
        for(int i = pos-1; i< n-1;i++){
            *(p+i) = *(p+i+1);
        }
        n--;
        p = (float*)realloc(p, n* sizeof(float));
        if(p==NULL){
            printf("Memory Reacollocation Failed!\n");
            free(p);
            return 1;
        }
        total=0, discount=0, payable=0, expensive=0;
        for(int i=0; i<n;i++){
            total += *(p+i);
            if(*(p+i)>2000){
                discount += *(p+i) * 0.15;
            }
            if(*(p+i)>expensive){
                expensive = *(p+i);
            }
        }
        payable = total-discount;
        printf("\nUpdated Cart:\n");
        for(int i=0; i<n; i++){
            printf("Product %d: Rs. %f\n", i+1, *(p+i));
        }
        printf("Updated Total Price: %f\n", total);
        printf("Updated Total Discount: %f\n", discount);
        printf("Updated Final Payable Amount: %f\n", payable);
        printf("Updated Most Expensive product price: %f\n", expensive);
    }
    else{
        printf("Cannot remove product. Only one product in the cart.\n");
    }
    free(p);

    return 0;
}