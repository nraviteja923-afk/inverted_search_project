#include "inverted_search.h"

void save_database(void)
{
    FILE *fp = fopen(INDEX_FILE, "w");
    int i;
    Word *w;
    File *f;

    if (fp == NULL)
    {
        perror("Unable to save database");
        return;
    }

    /* Format: word filename frequency */
    for (i = 0; i < SIZE; i++)
    {
        for (w = hash_table[i]; w != NULL; w = w->link)
        {
            for (f = w->file_link; f != NULL; f = f->link)
                fprintf(fp, "%s %s %d\n", w->word, f->filename, f->word_count);
        }
    }

    fclose(fp);
    printf("Database saved to %s\n", INDEX_FILE);
}

void load_database(void)
{
    FILE *fp = fopen(INDEX_FILE, "r");
    char word_text[WORD_SIZE], filename[FNAME_SIZE];
    int count, index;

    if (fp == NULL)
    {
        printf("No saved database found (%s)\n", INDEX_FILE);
        return;
    }

    while (fscanf(fp, "%63s %255s %d", word_text, filename, &count) == 3)
    {
        Word *w;
        File *f;

        index = get_index(word_text);
        w = hash_table[index];
        while (w != NULL && strcmp(w->word, word_text) != 0)
            w = w->link;

        if (w == NULL)
        {
            w = calloc(1, sizeof(Word));
            if (w == NULL)
                break;
            strcpy(w->word, word_text);
            w->link = hash_table[index];
            hash_table[index] = w;
        }

        f = w->file_link;
        while (f != NULL && strcmp(f->filename, filename) != 0)
            f = f->link;

        if (f == NULL)
        {
            f = calloc(1, sizeof(File));
            if (f == NULL)
                break;
            strcpy(f->filename, filename);
            f->link = w->file_link;
            w->file_link = f;
            w->file_count++;
        }
        f->word_count = count;
    }

    fclose(fp);
    printf("Database loaded from %s\n", INDEX_FILE);
}
