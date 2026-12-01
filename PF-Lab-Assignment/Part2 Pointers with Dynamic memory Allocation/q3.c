#include<stdio.h>
#include<stdlib.h>
int main(){
    int *attempt,n,failed_logins=0;
    int highest=0, suspicious=0;
    printf("Enter the number of Employees: ");
    scanf("%d",&n);
    attempt=(int*)malloc(n*sizeof(int));
    if(attempt==NULL){
        printf("Memory Allocation Failed");
        free(attempt);
        return 1;
    }
    for(int i=0;i<n;i++){
        printf("Enter the number of failed login attempts for Employee %d: ",i+1);
        scanf("%d", attempt+i);
    }
    for(int i=0;i<n;i++){
        failed_logins+=*(attempt+i);
        if(*(attempt+i)> highest){
            highest = *(attempt +i);
        }
        if(*(attempt +i)>5){
            suspicious++;
        }
    }
    printf("Total failed login attempts: %d\n",failed_logins);
    printf("Highest failed login attempts: %d\n",highest);
    printf("Number of suspicious emplyees: %d\n", suspicious);
    int *suspicious_employees = (int*)malloc(suspicious*sizeof(int));
    if(suspicious_employees==NULL){
        printf("Memory Allocation Failed!");
        free(suspicious_employees);
        return 1;
    }
    int j=0;
    for(int i=0;i<n;i++){
        if(*(attempt+i)>5){
            *(suspicious_employees+j)=i+1;
            j++;
        }
    }
    printf("Suspicious Employees\n");
    for(int i=0;i<suspicious;i++){
        printf("Employee %d\n",*(suspicious_employees+i));
    }
    free(attempt);
    free(suspicious_employees);
    return 0;
}