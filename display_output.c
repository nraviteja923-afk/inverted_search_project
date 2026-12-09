#include "inverted_search.h"

void display_output(File *output_list)
{
    File *temp = output_list;

    while (temp != NULL)
    {
        printf("%s : %d\n", temp->filename, temp->word_count);
        temp = temp->link;
    }
}

void display_database(void)
{
    int i, found = 0;
    Word *w;
    File *f;

    printf("\nINDEX\tWORD\tFILE COUNT\tFILE NAME\tWORD COUNT\n");
    printf("---------------------------------------------------------\n");

    for (i = 0; i < SIZE; i++)
    {
        w = hash_table[i];
        while (w != NULL)
        {
            found = 1;
            f=w->file_link;
            while(f!=NULL)
            {
            
                printf(" %d\t%s  \t%d \t\t%s \t%d \n",
                       i,
                       w->word,
                       w->file_count,
                       f->filename,
                       f->word_count);

                f = f->link;
            }
            w = w->link;
        }
    }

    if (!found)
        printf("Database is empty\n");
}
