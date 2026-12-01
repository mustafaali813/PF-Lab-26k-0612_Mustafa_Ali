#include <stdio.h>
#include <string.h>

int countMotif(char sequence[], char motif[], int position) {
    int sequenceLength = strlen(sequence);
    int motifLength = strlen(motif);

    if (position + motifLength > sequenceLength)
        return 0;

    if (strncmp(sequence + position, motif, motifLength) == 0)
        return 1 + countMotif(sequence, motif, position + 1);

    return countMotif(sequence, motif, position + 1);
}

int main() {
    char dna[10][100], motif[21];
    int n, i, count, highest = -1;
    int highestSample = 0, absent = 0;

    printf("Enter number of DNA samples: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Enter DNA sequence: ");
        scanf("%99s", dna[i]);
    }

    printf("Enter DNA motif: ");
    scanf("%20s", motif);

    for (i = 0; i < n; i++) {
        count = countMotif(dna[i], motif, 0);

        printf("Sample %d: %d occurrences\n", i + 1, count);

        if (count == 0)
            absent++;

        if (count > highest) {
            highest = count;
            highestSample = i + 1;
        }
    }

    printf("Highest Occurrences: Sample %d\n", highestSample);
    printf("Samples Without Motif: %d\n", absent);

    return 0;
}