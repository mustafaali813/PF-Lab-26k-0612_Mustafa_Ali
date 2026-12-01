#include <stdio.h>
#include <string.h>
#include <ctype.h>

int countChar(char str[], char ch, int i)
{
    if (str[i] == '\0')
        return 0;

    return (str[i] == ch) + countChar(str, ch, i + 1);
}

void toLowerCase(char str[])
{
    int i = 0;

    while (str[i] != '\0')
    {
        str[i] = tolower(str[i]);
        i++;
    }
}

int isAnagram(char word[], char target[])
{
    if (strlen(word) != strlen(target))
        return 0;

    for (char ch = 'a'; ch <= 'z'; ch++)
    {
        if (countChar(word, ch, 0) != countChar(target, ch, 0))
            return 0;
    }

    return 1;
}

int main()
{
    char words[20][50], target[50];
    int n, total = 0;

    printf("Enter number of dictionary words: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++)
    {
        scanf("%49s", words[i]);
        toLowerCase(words[i]);
    }

    printf("Enter target word: ");
    scanf("%49s", target);
    toLowerCase(target);

    printf("Valid Anagrams:\n");

    for (int i = 0; i < n; i++)
    {
        if (strcmp(words[i], target) != 0 &&
            isAnagram(words[i], target))
        {
            printf("%s\n", words[i]);
            total++;
        }
    }

    printf("Total Anagrams: %d\n", total);

    return 0;
}