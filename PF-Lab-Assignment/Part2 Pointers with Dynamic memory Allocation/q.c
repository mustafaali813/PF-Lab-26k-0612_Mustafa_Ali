#include<stdio.h>
#include<stdlib.h>
int main(){
    int n;
    float *fares,*earning,*thresholdEarning;
    int count, highestRide =0;
    float minimumThreshold, ridefare, commission, totalearning, highest =0;
    printf("Enter Number of completed rides: ");
    scanf("%d", &n);
    fares = (float*)malloc(n*sizeof(float));
    if(fares==NULL){
        printf("Memory Allocation Fialed!\n");
        return 1;
    }
    earning = (float*)malloc(n* sizeof(float));
    if(earning==NULL){
        printf("Memory Allocation Fialed!\n");
        return 1;
    }
    for(int i=0; i<n; i++){
        printf("Enter fare for ride %d: ", i+1);
        scanf("%f", fares+i);
        *(earning+i) = *(fares+i) *0.90;
        commission += *(fares+i)*0.10;
        totalearning += *(earning+i);
        if(*(earning+i)>highest){
            highest = *(earning +i);
            highestRide = i+1;
        }
    }
    printf("Total Company Commission: %f\n", commission);
    printf("Total Riders Earning: %f\n", totalearning);
    printf("Highest Earning Ride: %d\n", highestRide);
    printf("Enter minimum threshold earning: ");
    scanf("%f", &minimumThreshold);
    for(int i=0; i<n; i++){
        if(*(earning+i)> minimumThreshold){
            count++;
        }
    }
    if(count> 0){
        thresholdEarning = (float*)malloc(count*sizeof(float));
        if(thresholdEarning == NULL){
            printf("Memory Alloction Failed!\n");
            free(fares);
            free(earning);
            return 1;
        }
        count = 0;

        for (int i = 0; i < n; i++) {
            if (*(earning + i) >= minimumThreshold) {
                *(thresholdEarning + count) = *(earning + i);
                count++;
            }
        }

        printf("Selected Earnings:\n");

        for (int i = 0; i < count; i++)
            printf("%.2f\n", *(thresholdEarning + i));

        free(thresholdEarning);
    } else {
        printf("NO QUALIFYING RIDES\n");
    }

    free(fares);
    free(earning);


    return 0;
}