#include "inverted.h"

//Display database
void display_database(Hash_table *table)
{
    int i;
    int found=0;
    printf("\n%-10s %-20s %-12s %-25s %-12s\n","Index","Word","File Count","File Name","Word Count");

    for(i=0;i<HASH_SIZE;i++)
    {
        Main_node *temp=table->head[i];
        while(temp!=NULL)
        {
            found=1;
            Sub_node *sub=temp->sub_link;
            while(sub!=NULL)
            {
                printf("%-10d %-20s %-12d %-25s %-12d\n",i,temp->word,temp->file_count,sub->file_name,sub->word_count);
                sub=sub->link;
            }
            temp=temp->link;
        }
    }
    if(found==0)
    {
        printf("Database is empty. Create or update database first.\n");
    }
}
