#include "inverted_search.h"

/* Load the saved index into the global hash table. */
word *create_indexlist(FILE *index_file, Word *index_list)
{
    char word_text[WORD_SIZE], filename[FNAME_SIZE];
    int count, index;

    (void)index_list; /* The project uses the global 27-bucket hash table. */

    if (index_file == NULL)
        return index_list;

    while (fscanf(index_file, "%s %s %d", word_text, filename, &count) == 3)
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
                return index_list;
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
                return index_list;
            strcpy(f->filename, filename);
            f->link = w->file_link;
            w->file_link = f;
            w->file_count++;
        }
        f->word_count = count;
    }

    return index_list;
}
