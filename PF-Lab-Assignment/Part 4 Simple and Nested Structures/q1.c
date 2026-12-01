#include<stdio.h>
struct Room{
    char roomtype[50];
    float dailycharges;
};
struct Patient{
    char patientName[50];
    int patientID;
    int age;
    int days;
    float treatmentCharges;
    struct Room room;
    float totalBill; 

};
int main(){
    int n, roomChoice;
    struct Patient patient[20];
    float revenue;
    int highestIndex =0;
    printf("Enter the number of patients max(20): ");
    scanf("%d", &n);
    if(n<1 || n>20){
        printf("Invalid input! Number of patients must not exceed 20..\n");
        return 1;
    }
    for(int i=0; i<n; i++){
        printf("Enter details for Patient %d:\n", i+1);
        printf("Enter patient Name: ");
        scanf("%49s", patient[i].patientName);
        printf("Enter patien ID: ");
        scanf("%d", &patient[i].patientID);
        printf("Enter patient's age: ");
        scanf("%d", &patient[i].age);
        printf("Enter Number of days stay: ");
        scanf("%d", &patient[i].days);
        printf("Enter Treatment Charges: ");
        scanf("%f", &patient[i].treatmentCharges);
        printf("Select room type:\n");
        printf("1.General (Rs. 2000 per day)\n");
        printf("2.Semi-Private (Rs. 4000 per day)\n");
        printf("3.Private (Rs 7000 per day)\n");
        scanf("%d", &roomChoice);
        if(roomChoice ==1){
            sprintf(patient[i].room.roomtype,"General");
            patient[i].room.dailycharges = 2000;
        }
        else if(roomChoice == 2){
            sprintf(patient[i].room.roomtype, "Semi-Private");
            patient[i].room.dailycharges = 4000;
        }
        else{
            sprintf(patient[i].room.roomtype, "Private");
            patient[i].room.dailycharges = 7000;
        }
        patient[i].totalBill = (patient[i].room.dailycharges* patient[i].days) + patient[i].treatmentCharges;
         if (patient[i].age >= 60)
        {
            patient[i].totalBill =
                patient[i].totalBill * 0.90;
        }
        revenue += patient[i].totalBill;
        if(patient[i].totalBill > patient[highestIndex].totalBill){
            highestIndex = i;
        }
    }
    printf("====Patient Bill====");
    for(int i =0; i<n; i++){
        printf("Patient Name: %s", patient[i].patientName);
        printf("Patient ID: %d", patient[i].patientID);
        printf("Patient Age: %d", patient[i].age);
        printf("Days Stayed: %d", patient[i].days);
        printf("Room Type: %s\n", patient[i].room.roomtype);
        printf("Final Bill: Rs. %.2f\n", patient[i].totalBill);
    }
    printf("====Hospital Summary====\n");
    printf("Highest Bill Patient: %s\n",
           patient[highestIndex].patientName);

    printf("Highest Bill: Rs. %.2f\n",
           patient[highestIndex].totalBill);

    printf("Total Hospital Revenue: Rs. %.2f\n", revenue);

    return 0;
}