#include <stdio.h>
#include <string.h>

int countRun(char str[], int i, char ch)
{
    if (str[i] == '\0' || str[i] != ch)
        return 0;

    return 1 + countRun(str, i + 1, ch);
}

void encode(char str[], int i, char result[])
{
    if (str[i] == '\0')
        return;

    int count = countRun(str, i, str[i]);

    char part[20];

    sprintf(part, "%c%d", str[i], count);
    strcat(result, part);

    encode(str, i + count, result);
}

int main()
{
    char logs[10][81], compressed[10][161];
    int n, reduced = 0;

    printf("Enter number of delivery logs: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++)
    {
        printf("Enter log %d: ", i + 1);
        scanf("%80s", logs[i]);

        compressed[i][0] = '\0';
        encode(logs[i], 0, compressed[i]);
    }

    for (int i = 0; i < n; i++)
    {
        int originalLength = strlen(logs[i]);
        int compressedLength = strlen(compressed[i]);

        printf("\nLog %d: %s\n", i + 1, compressed[i]);
        printf("Original Length: %d\n", originalLength);
        printf("Compressed Length: %d\n", compressedLength);

        if (compressedLength < originalLength)
            reduced++;
    }

    printf("\nLogs With Reduced Length: %d\n", reduced);

    return 0;
}