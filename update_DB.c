#include "inverted.h"

//Update database from backup file
int update_database(Hash_table *table)
{
    char filename[FILE_SIZE];
    char line[4096];
    char *token;
    FILE *fptr;
    int index;
    int count;

    printf("Enter backup file name (.txt): ");
    scanf("%255s",filename);

    if(check_file_extension(filename)==FAILURE)
    {
        printf("Invalid file extension. Only .txt files are allowed.\n");
        return FAILURE;
    }

    fptr=fopen(filename,"r");
    if(fptr==NULL)
    {
        printf("Unable to open backup file.\n");
        return FAILURE;
    }

    if(fgetc(fptr)==EOF)
    {
        printf("Backup file is empty.\n");
        fclose(fptr);
        return FAILURE;
    }
    rewind(fptr);

    while(fgets(line,sizeof(line),fptr)!=NULL)
    {
        token=strtok(line,";#\r\n");
        if(token==NULL)
        {
            continue;
        }
        index=atoi(token);
        if(index<0 || index>=HASH_SIZE)
        {
            continue;
        }

        token=strtok(NULL,";#\r\n");
        if(token==NULL || strlen(token)>=WORD_SIZE)
        {
            continue;
        }
        char word[WORD_SIZE];
        strcpy(word,token);

        token=strtok(NULL,";#\r\n");
        if(token==NULL)
        {
            continue;
        }

        while(1)
        {
            token=strtok(NULL,";#\r\n");
            if(token==NULL)
            {
                break;
            }
            if(strlen(token)>=FILE_SIZE)
            {
                break;
            }
            char file[FILE_SIZE];
            strcpy(file,token);

            token=strtok(NULL,";#\r\n");
            if(token==NULL)
            {
                break;
            }
            count=atoi(token);
            if(count<1)
            {
                continue;
            }

            Main_node *temp=table->head[index];
            while(temp!=NULL && strcmp(temp->word,word)!=0)
            {
                temp=temp->link;
            }

            if(temp==NULL)
            {
                insert_word(&table->head[index],word,file);
            }

            temp=table->head[index];
            while(temp!=NULL && strcmp(temp->word,word)!=0)
            {
                temp=temp->link;
            }

            if(temp!=NULL)
            {
                Sub_node *sub=temp->sub_link;
                while(sub!=NULL && strcmp(sub->file_name,file)!=0)
                {
                    sub=sub->link;
                }
                if(sub==NULL)
                {
                    insert_word(&table->head[index],word,file);
                }

                temp=table->head[index];
                while(temp!=NULL && strcmp(temp->word,word)!=0)
                {
                    temp=temp->link;
                }

                if(temp!=NULL)
                {
                    sub=temp->sub_link;
                    while(sub!=NULL)
                    {
                        if(strcmp(sub->file_name,file)==0)
                        {
                            sub->word_count=count;
                            break;
                        }
                        sub=sub->link;
                    }
                }
            }
        }
    }

    fclose(fptr);
    printf("Database updated successfully.\n");
    return SUCCESS;
}
