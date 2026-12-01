#include <stdio.h>
#include <stdlib.h>

int main() {
    int compartments, count = 0, total = 0;
    int *storage, *readPtr, *writePtr, *endPtr;

    printf("Enter number of compartments: ");
    scanf("%d", &compartments);

    if (compartments <= 0) {
        printf("WAREHOUSE EMPTY\n");
        return 0;
    }

    storage = (int *)malloc(compartments * sizeof(int));

    if (storage == NULL) {
        printf("Memory Allocation Failed\n");
        return 1;
    }

    printf("Enter stock quantities:\n");

    readPtr = storage;
    endPtr = storage + compartments;

    while (readPtr < endPtr) {
        scanf("%d", readPtr);
        readPtr++;
    }

    readPtr = storage;
    writePtr = storage;

    while (readPtr < endPtr) {
        if (*readPtr != 0) {
            *writePtr = *readPtr;
            writePtr++;
        } else {
            count++;
        }

        readPtr++;
    }

    if (writePtr == storage) {
        free(storage);
        printf("WAREHOUSE EMPTY\n");
        return 0;
    }

    int remaining = writePtr - storage;

    int *temp = (int *)realloc(storage, remaining * sizeof(int));

    if (temp == NULL) {
        free(storage);
        printf("Memory Reallocation Failed\n");
        return 1;
    }

    storage = temp;

    printf("=== Updated List ===\n");

    readPtr = storage;
    endPtr = storage + remaining;

    while (readPtr < endPtr) {
        printf("%d ", *readPtr);
        total += *readPtr;
        readPtr++;
    }

    printf("\nRemoved Compartments: %d\n", count);
    printf("Total Remaining Stock: %d\n", total);

    free(storage);

    return 0;
}
