#include "inverted.h"
//file extension check
int check_file_extension(char *filename)
{
    int len=strlen(filename);
    if(len>4 && strcmp(filename + len-4,".txt")==0)
    {
        return SUCCESS;
    }
    return FAILURE;
}
//Checking whether the file exists and is empty
int check_file_empty(char *filename)
{
    FILE *fptr;
    fptr=fopen(filename,"r");
    if(fptr==NULL)
    {
        return FAILURE;
    }
    fseek(fptr,0,SEEK_END);
    if(ftell(fptr)==0)
    {
        fclose(fptr);
        return FAILURE;
    }
    fclose(fptr);
    return SUCCESS;
}
//Checking whether a file is already added
int check_duplicate(F_list *head,char *filename)
{
    while(head!=NULL)
    {
        if(strcmp(head->file_name,filename)==0)
        {
            return SUCCESS;
        }
        head=head->link;
    }
    return FAILURE;
}
//Creating a node and inserting a filename
int insert_last(F_list **head,char *filename)
{
    F_list *new;
    new=malloc(sizeof(F_list));
    if(new==NULL)
    {
        return FAILURE;
    }
    strcpy(new->file_name,filename);
    new->link=NULL;
    if(*head==NULL)
    {
        *head=new;
        return SUCCESS;
    }
    F_list *temp=*head;
    while(temp->link!=NULL)
    {
        temp=temp->link;
    }
    temp->link=new;
    return SUCCESS;
}
//Validating command line arguments
int validate_arguments(int argc,char *argv[],F_list **f_head)
{
    int i;
    int count=0;

    if(argc<2)
    {
        printf("ERROR: Pass input .txt files through command line.\n");
        return FAILURE;
    }

    for(i=1;i<argc;i++)
    {
        if(check_file_extension(argv[i])==FAILURE)
        {
            printf("Invalid file extension: %s\n",argv[i]);
            continue;
        }
        if(strlen(argv[i])>=FILE_SIZE)
        {
            printf("Filename is too long: %s\n",argv[i]);
            continue;
        }
        if(check_file_empty(argv[i])==FAILURE)
        {
            printf("File is empty or cannot be opened: %s\n",argv[i]);
            continue;
        }
        if(check_duplicate(*f_head,argv[i])==SUCCESS)
        {
            printf("Duplicate file ignored: %s\n",argv[i]);
            continue;
        }
        if(insert_last(f_head,argv[i])==SUCCESS)
        {
            count++;
        }
    }

    if(count==0)
    {
        return FAILURE;
    }
    return SUCCESS;
}

//Free filename linked list
void free_file_list(F_list **head)
{
    F_list *temp;
    while(*head!=NULL)
    {
        temp=*head;
        *head=(*head)->link;
        free(temp);
    }
}