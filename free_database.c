#include "inverted_search.h"

void free_database(void)
{
    int i;
    Word *w, *wnext;
    File *f, *fnext;

    for (i = 0; i < SIZE; i++)
    {
        w = hash_table[i];
        while (w != NULL)
        {
            wnext = w->link;
            f = w->file_link;
            while (f != NULL)
            {
                fnext = f->link;
                free(f);
                f = fnext;
            }
            free(w);
            w = wnext;
        }
        hash_table[i] = NULL;
    }
}
