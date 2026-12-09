#include "inverted_search.h"

void create_database(FILE *filelist) ////temparary file pointer
{
    char filename[FNAME_SIZE];
    FILE *datafile;
    int index;

    if (filelist == NULL) //checking for files present or not
        return;

    while (fscanf(filelist, "%s", filename) == 1)
    {
        datafile = fopen(filename, "r");
        if (datafile == NULL)
        {
            printf("Warning: Cannot open %s\n", filename);
            continue;
        }

        /* Each bucket is a linked list of words. Read tokens and place
           each word in the bucket determined by its first character. */
        {
            char token[WORD_SIZE];
            int ch, len = 0;

            while ((ch = fgetc(datafile)) != EOF)
            {
                if (isalnum((unsigned char)ch) || ch == '_')
                {
                    if (len < WORD_SIZE - 1)
                        token[len++] = (char)tolower((unsigned char)ch);
                }
                else if (len > 0)
                {
                    token[len] = '\0';
                    index = get_index(token);
                    {
                        FILE *tmp = tmpfile();
                        if (tmp != NULL)
                        {
                            fprintf(tmp, "%s ", token);
                            rewind(tmp);
                            /* read_datafile handles tokenization and counts */
                            hash_table[index] = read_datafile(tmp, hash_table[index], filename);
                            fclose(tmp);
                        }
                    }
                    len = 0;
                }
            }

            if (len > 0)
            {
                token[len] = '\0';
                index = get_index(token);
                {
                    FILE *tmp = tmpfile();
                    if (tmp != NULL)
                    {
                        fprintf(tmp, "%s ", token);
                        rewind(tmp);
                        hash_table[index] = read_datafile(tmp, hash_table[index], filename);
                        fclose(tmp);
                    }
                }
            }
        }

        fclose(datafile);
    }
}
