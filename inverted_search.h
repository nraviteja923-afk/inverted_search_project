#ifndef INVERTED_SEARCH_H
#define INVERTED_SEARCH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SIZE 27
#define WORD_SIZE 50
#define FNAME_SIZE 40
#define INDEX_FILE "database.txt"

typedef struct file
{
    char filename[FNAME_SIZE];
    int word_count;
    struct file *link;
} File;

typedef struct word
{
    char word[WORD_SIZE];
    int file_count;
    File *file_link;
    struct word *link;
} Word;

typedef Word word;

extern Word *hash_table[SIZE];

int get_index(const char *str);
word *read_datafile(FILE *file, word *wordlist, char *filename);

void create_database(FILE *filelist);
void display_output(File *output_list);
char *input_from_user(void);
void search_database(void);
void save_database(void);
void load_database(void);
void free_database(void);
void display_database(void);

#endif
