#include <stdio.h>
#include <string.h>
#include <ctype.h>

void normalize(char str[], char result[], int i, int j)
{
    if (str[i] == '\0')
    {
        result[j] = '\0';
        return;
    }

    if (isalnum((unsigned char)str[i]))
    {
        result[j] = toupper((unsigned char)str[i]);
        normalize(str, result, i + 1, j + 1);
    }
    else
    {
        normalize(str, result, i + 1, j);
    }
}

int main()
{
    char codes[20][60], normalized[20][60];
    int n, unique = 0, duplicates = 0;

    printf("Enter number of ticket codes: ");
    scanf("%d", &n);
    getchar();

    for (int i = 0; i < n; i++)
    {
        fgets(codes[i], sizeof(codes[i]), stdin);
        codes[i][strcspn(codes[i], "\n")] = '\0';

        normalize(codes[i], normalized[i], 0, 0);
    }

    printf("\nOriginal Codes and Normalized Codes:\n");

    for (int i = 0; i < n; i++)
    {
        printf("%s -> %s\n", codes[i], normalized[i]);

        if (normalized[i][0] == '\0')
            continue;

        int found = 0;

        for (int j = 0; j < i; j++)
        {
            if (strcmp(normalized[i], normalized[j]) == 0)
            {
                found = 1;
                break;
            }
        }

        if (found)
            duplicates++;
        else
            unique++;
    }

    printf("Unique Valid Tickets: %d\n", unique);
    printf("Duplicate Entries: %d\n", duplicates);

    return 0;
}