#include "inverted_search.h"

char *input_from_user(void)
{
    char *str = malloc(WORD_SIZE);
    int ch;

    if (str == NULL)
        return NULL;

    printf("Enter the word to search: ");
    if (scanf("%63s", str) != 1)
    {
        free(str);
        return NULL;
    }

    /* Normalize search word to lowercase. */
    for (ch = 0; str[ch] != '\0'; ch++)
        str[ch] = (char)tolower((unsigned char)str[ch]);

    return str;
}
