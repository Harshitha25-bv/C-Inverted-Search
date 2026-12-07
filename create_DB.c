#include "inverted.h"

//Insert word and filename into database
int insert_word(Main_node **head,char *word,char *filename)
{
    Main_node *temp=*head;
    Main_node *prev=NULL;

    while(temp!=NULL && strcmp(temp->word,word)<0)
    {
        prev=temp;
        temp=temp->link;
    }

    if(temp==NULL || strcmp(temp->word,word)!=0)
    {
        Main_node *new;
        new=malloc(sizeof(Main_node));
        if(new==NULL)
        {
            return FAILURE;
        }
        strcpy(new->word,word);
        new->file_count=0;
        new->sub_link=NULL;
        new->link=temp;

        if(prev==NULL)
        {
            *head=new;
        }
        else
        {
            prev->link=new;
        }
        temp=new;
    }

    Sub_node *sub=temp->sub_link;
    while(sub!=NULL)
    {
        if(strcmp(sub->file_name,filename)==0)
        {
            sub->word_count++;
            return SUCCESS;
        }
        sub=sub->link;
    }

    Sub_node *new_sub;
    new_sub=malloc(sizeof(Sub_node));
    if(new_sub==NULL)
    {
        return FAILURE;
    }
    strcpy(new_sub->file_name,filename);
    new_sub->word_count=1;
    new_sub->link=NULL;

    if(temp->sub_link==NULL)
    {
        temp->sub_link=new_sub;
    }
    else
    {
        sub=temp->sub_link;
        while(sub->link!=NULL)
        {
            sub=sub->link;
        }
        sub->link=new_sub;
    }
    temp->file_count++;
    return SUCCESS;
}

//Create database from input files
void create_database(Hash_table *table,F_list *head)
{
    FILE *fptr;
    char word[WORD_SIZE];
    int index;
    int i;

    if(head==NULL)
    {
        printf("No files to process.\n");
        return;
    }

    while(head!=NULL)
    {
        fptr=fopen(head->file_name,"r");
        if(fptr==NULL)
        {
            printf("Unable to open %s\n",head->file_name);
            head=head->link;
            continue;
        }

        while(fscanf(fptr,"%99s",word)==1)
        {
            for(i=0;word[i]!='\0';i++)
            {
                word[i]=(char)tolower((unsigned char)word[i]);
            }

            if(word[0]>='a' && word[0]<='z')
            {
                index=word[0]-'a';
            }
            else
            {
                index=26;
            }
            insert_word(&table->head[index],word,head->file_name);
        }
        fclose(fptr);
        head=head->link;
    }
    printf("Database created successfully.\n");
}
