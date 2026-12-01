#include<stdio.h>
#include<stdlib.h>
#include<math.h>
int main(){
    int n;
    float highest, lowest, total =0;
    float average, difference, newTemp;
    float *temp, *ptr, *t;
    printf("Enter number of days: ");
    scanf("%d", &n);
    temp = (float*)malloc(n*sizeof(float));
    if(temp==NULL){
        printf("Memory Allocation Failed!");
        free(temp);
        return 1;
    }
    ptr = temp;
    while(ptr < temp+n){
        printf("Enter temperature for day %d: ", (int)(ptr-temp+1));
        scanf("%f", ptr);
        ptr++;
    }
    highest = *temp;
    lowest = *temp;
    ptr = temp;
    while(ptr < temp+n){
        if(*ptr> highest){
            highest =*ptr;
        }
        if(*ptr< lowest){
            lowest = *ptr;
        }
        total += *ptr;
        ptr++;
    }
    printf("Highest temperature: %.2f\n", highest);
    printf("Lowest temperature: %.2f\n", lowest);
    average = total/n;
    printf("Average temperature: %.2f\n", average);
    printf("Sudden Temperature Changes:\n");
    ptr = temp;
    while(ptr < temp +n -1){
        difference = fabs(*(ptr+1)-*(ptr));
        if(difference >8){
            printf("Day %d and Day %d: %.2f\n", (int)(ptr-temp+1), (int)(ptr-temp+2), difference);
        }
        ptr++;
    }
    printf("Enter temperature for next day: ");
    scanf("%f", &newTemp);
    t = (float*)realloc(temp, (n+1)*sizeof(float));
    if(t==NULL){
        printf("Memory Allocation Failed!");
        free(t);
        return 1;
    }
    temp = t;
    *(temp + n) = newTemp;
    difference = fabs(newTemp - *(temp+n-1));
    if(difference>8){
        printf("Sudden Changes in Temperature Occur!\n");
    }
    else{
        printf("No Sudden changes in temperature occur!\n");
    }
    total += newTemp;
    average =0;
    average = total/n+1;
    printf("Updated Total Temperature: %.2f\n",total);
    printf("Updated Average Temperature: %.2f\n", average);
    free(temp);
    return 0;
}