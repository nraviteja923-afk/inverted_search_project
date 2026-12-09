#include "inverted_search.h"

void search_database(void)
{
    char *key = input_from_user();
    int index;
    Word *w;

    if (key == NULL)
        return;

    index = get_index(key);
    w = hash_table[index];

    while (w != NULL && strcmp(w->word, key) != 0)
        w = w->link;

    if (w == NULL)
        printf("Word '%s' not found\n", key);
    else
    {
        printf("Word: %s\nFiles containing this word: %d\n",
               w->word, w->file_count);
        display_output(w->file_link);
    }

    free(key);
}
