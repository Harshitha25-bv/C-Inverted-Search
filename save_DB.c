#include "inverted.h"

//Save database into backup file
void save_database(Hash_table *table)
{
    char filename[FILE_SIZE];
    char choice;
    FILE *fptr;
    int i;

    printf("Enter backup file name (.txt): ");
    scanf("%255s",filename);

    if(check_file_extension(filename)==FAILURE)
    {
        printf("Invalid file extension. Only .txt files are allowed.\n");
        return;
    }

    fptr=fopen(filename,"r");
    if(fptr!=NULL)
    {
        fclose(fptr);
        printf("File already exists. Overwrite? (y/n): ");
        scanf(" %c",&choice);
        if(choice!='y' && choice!='Y')
        {
            printf("Save cancelled.\n");
            return;
        }
    }

    fptr=fopen(filename,"w");
    if(fptr==NULL)
    {
        printf("Unable to create backup file.\n");
        return;
    }

    for(i=0;i<HASH_SIZE;i++)
    {
        Main_node *temp=table->head[i];
        while(temp!=NULL)
        {
            fprintf(fptr,"#%d;%s;%d;",i,temp->word,temp->file_count);
            Sub_node *sub=temp->sub_link;
            while(sub!=NULL)
            {
                fprintf(fptr,"%s;%d;",sub->file_name,sub->word_count);
                sub=sub->link;
            }
            fprintf(fptr,"#\n");
            temp=temp->link;
        }
    }
    fclose(fptr);
    printf("Database saved successfully to %s\n",filename);
}
