/*
Name        : Harshitha Bharadwaj V
Project     : Inverted Search
Description : This project implements an inverted search database using hashing and linked lists. It creates an index of words from multiple text files and supports searching, displaying, saving and updating the database.
Date        : 25-11-2026
*/
#include "inverted.h"

//Initialize hash table
void initialize(Hash_table *table)
{
    int i;
    for(i=0;i<HASH_SIZE;i++)
    {
        table->head[i]=NULL;
    }
}

//Main function
int main(int argc,char *argv[])
{
    Hash_table table;
    F_list *f_head=NULL;
    int ch=0;
    int create_flag=0;
    int update_flag=0;
    int c;

    initialize(&table);

    if(validate_arguments(argc,argv,&f_head)==FAILURE)
    {
        printf("No valid input files available.\n");
        free_file_list(&f_head);
        return 0;
    }

    do
    {
        printf("\n1. Create Database\n");
        printf("2. Display Database\n");
        printf("3. Search Word\n");
        printf("4. Save Database\n");
        printf("5. Update Database\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");

        if(scanf("%d",&ch)!=1)
        {
            printf("Invalid input.\n");
            while((c=getchar())!='\n' && c!=EOF);
            if(c==EOF)
            {
                break;
            }
            continue;
        }

        switch(ch)
        {
            case 1:
                if(create_flag==0)
                {
                    create_database(&table,f_head);
                    create_flag=1;
                }
                else
                {
                    printf("Database can be created only once.\n");
                }
                break;

            case 2:
                display_database(&table);
                break;

            case 3:
                search_word(&table);
                break;

            case 4:
                save_database(&table);
                break;

            case 5:
                if(create_flag==0 && update_flag==0)
                {
                    if(update_database(&table)==SUCCESS)
                    {
                        update_flag=1;
                    }
                }
                else
                {
                    printf("Database update is not allowed now.\n");
                }
                break;

            case 6:
                printf("Exiting the program.\n");
                break;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    }while(ch!=6);

    free_database(&table);
    free_file_list(&f_head);
    return 0;
}
