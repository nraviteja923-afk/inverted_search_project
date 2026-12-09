#include "inverted_search.h"

Word *hash_table[SIZE] = {NULL}; //creating hash table with 27 indexs

int main(int argc, char *argv[])
{
    int choice, i;
    FILE *list;

    if (argc < 2) //minimum two inputs are required
    {
        printf("Usage: %s file1.txt file2.txt ...\n", argv[0]);
        return 1; //print error msg 
    }

    list = fopen("filelist_temp.txt", "w+"); //create temparary file
    if (list == NULL)
    {
        perror("Unable to create file list");// print error msg  if list is null
        return 1;
    }

    for (i = 1; i < argc; i++)// prints the temparary file
        fprintf(list, "%s\n", argv[i]);

    rewind(list); //start from begining
    create_database(list);
    fclose(list);//close temparary file
    remove("filelist_temp.txt");//remove temparary file

    while (1)
    {
        printf("\n----- INVERTED SEARCH MENU -----\n");
        printf("1. Display database\n");
        printf("2. Search word\n");
        printf("3. Save database\n");
        printf("4. Load database\n");
        printf("5. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input\n");//not of integers is invalid input
            break;
        }

        switch (choice)
        {
            case 1:
                display_database();
                break;
            case 2:
                search_database();
                break;
            case 3:
                save_database();
                break;
            case 4:
                free_database();
                load_database();
                break;
            case 5:
                free_database();
                return 0;
            default:
                printf("Invalid choice\n");
        }
    }

    free_database();
    return 0;
}
