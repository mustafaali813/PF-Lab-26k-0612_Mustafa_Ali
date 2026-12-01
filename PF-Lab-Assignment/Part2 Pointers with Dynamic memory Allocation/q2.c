#include<stdio.h>
#include<stdlib.h>
int main(){
    int n,extra,temp,count=0;
    float *marks, sum =0, average =0;
    printf("Enter the number of students: ");
    scanf("%d", &n);
    marks = (float*)malloc(n* sizeof(float));
    if(marks==NULL){
        printf("Memory Allocation Failed!\n");
        free(marks);
        return 1;
    }
    for(int i=0; i<n; i++){
        printf("Enter the marks of Student %d: ", i+1);
        scanf("%f", (marks +i));
    }
    for(int i=0; i<n; i++){
        sum += *(marks+i);
        if(*(marks+i)>70){
            count++;
        }
    }
    average = sum/n;
    for(int i=0; i<n-1; i++){
        for(int j =0; j<n-i-1; j++){
            if(*(marks+j)< *(marks+j+1)){
                temp = *(marks+j);
                *(marks+j) = *(marks+j+1);
                *(marks+j+1) = temp;
            }
        }
    }
    printf("\n===MERIT LIST===\n");
    for(int i=0; i<n; i++){
        printf("%d. %.2f\n", i+1, *(marks+i));
    }
    printf("Average Marks: %.2f\n", average);
    printf("Number of Students Scored Above 70: %d Students\n", count);
    printf("Enter the number of extra students to be added: ");
    scanf("%d", &extra);
    if(extra >0){
        marks = (float*)realloc(marks, (n+extra)* sizeof(float));
        if(marks ==NULL){
            printf("Memory Reallocation Failed!\n");
            free(marks);
            return 1;
        }
        for(int i=n; i<n+extra; i++){
            printf("Enter the marks of Student %d: ", i+1);
            scanf("%f", marks+i);
        }
        n += extra;
        sum =0, average =0, count =0;
        for(int i=0; i<n-1; i++){
            for(int j =0; j< n-i-1; j++){
                if(*(marks+j)<*(marks+j+1)){
                    temp = *(marks+j);
                    *(marks +j) = *(marks +j+1);
                    *(marks+j+1) = temp;
                }
            }
        }
    }
    printf("\n===UPDATED MERIT LIST===\n");
    for(int i=0; i<n; i++){
        printf("%d. %.2f\n", i+1, *(marks+i));
        sum += *(marks+i);
        if(*(marks+i)>70){
            count++;
        }
    }
    average = sum/n;
    printf("Updated Average Marks: %.2f\n", average);
    printf("Updated Number of Students Scored Above 70: %d Students\n", count);
    free(marks);
    return 0;
}