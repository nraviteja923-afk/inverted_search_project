#include "inverted_search.h"

int get_index(const char *str)//pic the word and return into hash table
{
    unsigned char ch;

    if (str == NULL || str[0] == '\0')// return empty string
        return 26;

    ch = (unsigned char)tolower((unsigned char)str[0]);//convert upper case to lower

    if (ch >= 'a' && ch <= 'z')
        return ch - 'a';//checking all are alphabet or not

    return 26;
}

static word *insert_word(word *head, const char *data, const char *filename)
{
    word *w = head;//word node pointer
    File *f;  //file node pointer

    while (w != NULL && strcmp(w->word, data) != 0)// checking word is present or not
        w = w->link;

    if (w == NULL)
    {
        w = calloc(1, sizeof(word));
        if (w == NULL)
            return head;

        strncpy(w->word, data, WORD_SIZE - 1);
        w->file_count = 0;
        w->file_link = NULL;
        w->link = head;
        head = w;
    }

    f = w->file_link;
    while (f != NULL && strcmp(f->filename, filename) != 0)
        f = f->link;

    if (f == NULL)
    {
        f = calloc(1, sizeof(File));
        if (f == NULL)
            return head;

        strncpy(f->filename, filename, FNAME_SIZE - 1);
        f->word_count = 0;
        f->link = w->file_link;
        w->file_link = f;
        w->file_count++;
    }

    f->word_count++;
    return head;
}

word *read_datafile(FILE *file, word *wordlist, char *filename)
{
    char token[WORD_SIZE];
    int ch, len = 0;

    if (file == NULL || filename == NULL)//checking valid file and filename
        return wordlist;

    while ((ch = fgetc(file)) != EOF)
    {
        if (isalnum((unsigned char)ch) || ch == '_')
        {
            if (len < WORD_SIZE - 1)
                token[len++] = (char)tolower((unsigned char)ch);
        }
        else if (len > 0)
        {
            token[len] = '\0';
            wordlist = insert_word(wordlist, token, filename);
            len = 0;
        }
    }

    if (len > 0)
    {
        token[len] = '\0';
        wordlist = insert_word(wordlist, token, filename);
    }

    return wordlist;
}
