#include "inverted.h"

//Search word in database
void search_word(Hash_table *table)
{
    char word[WORD_SIZE];
    int i;
    int index;

    printf("Enter the word to search: ");
    scanf("%99s",word);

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

    Main_node *temp=table->head[index];
    while(temp!=NULL)
    {
        if(strcmp(temp->word,word)==0)
        {
            printf("\nWord found: %s\n",temp->word);
            Sub_node *sub=temp->sub_link;
            while(sub!=NULL)
            {
                printf("File: %s  Word count: %d\n",sub->file_name,sub->word_count);
                sub=sub->link;
            }
            return;
        }
        temp=temp->link;
    }
    printf("Word not found in database.\n");
}