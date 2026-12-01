#include <stdio.h>

int main() {
    FILE *fp, *fo;
    char vote;
    int a = 0, b = 0, c = 0, invalid = 0;
    int highest, tie = 0;
    char winner;

    fp = fopen("votes.txt", "r");
    fo = fopen("election_results.txt", "w");

    if (fp == NULL || fo == NULL) {
        printf("File error\n");
        return 1;
    }

    while (fscanf(fp, " %c", &vote) == 1) {
        if (vote == 'A')
            a++;
        else if (vote == 'B')
            b++;
        else if (vote == 'C')
            c++;
        else
            invalid++;
    }

    fprintf(fo, "Candidate A: %d\n", a);
    fprintf(fo, "Candidate B: %d\n", b);
    fprintf(fo, "Candidate C: %d\n", c);
    fprintf(fo, "Valid Votes: %d\n", a + b + c);
    fprintf(fo, "Invalid Votes: %d\n", invalid);

    highest = a;
    winner = 'A';

    if (b > highest) {
        highest = b;
        winner = 'B';
    }

    if (c > highest) {
        highest = c;
        winner = 'C';
    }

    if (a == highest)
        tie++;

    if (b == highest)
        tie++;

    if (c == highest)
        tie++;

    if (tie > 1)
        fprintf(fo, "ELECTION TIED\n");
    else
        fprintf(fo, "Winner: Candidate %c\n", winner);

    fclose(fp);
    fclose(fo);

    return 0;
}