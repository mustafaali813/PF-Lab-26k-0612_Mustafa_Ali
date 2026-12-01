#include <stdio.h>
#include <string.h>

int commonPrefix(char codes[][30], int n, int position) {
    int i;

    if (codes[0][position] == '\0')
        return position;

    for (i = 1; i < n; i++) {
        if (codes[i][position] == '\0' ||
            codes[i][position] != codes[0][position])
            return position;
    }

    return commonPrefix(codes, n, position + 1);
}

int main() {
    char codes[20][30];
    int n, i, prefixLength, shortest = 0;

    printf("Enter number of parcels: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Enter tracking code: ");
        scanf("%29s", codes[i]);
    }

    prefixLength = commonPrefix(codes, n, 0);

    if (prefixLength == 0) {
        printf("NO COMMON PREFIX\n");
    } else {
        printf("Longest Common Prefix: ");

        for (i = 0; i < prefixLength; i++)
            printf("%c", codes[0][i]);

        printf("\nPrefix Length: %d\n", prefixLength);

        if (prefixLength < 3)
            printf("MIXED DISPATCH BATCH\n");
        else
            printf("COMMON DISPATCH ROUTE\n");
    }

    for (i = 1; i < n; i++) {
        if (strlen(codes[i]) < strlen(codes[shortest]))
            shortest = i;
    }

    printf("Shortest Tracking Code: %s\n", codes[shortest]);
    printf("Length: %lu\n", strlen(codes[shortest]));

    return 0;
}