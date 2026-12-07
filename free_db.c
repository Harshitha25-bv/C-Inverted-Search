#include "inverted.h"

//Free all allocated database nodes
void free_database(Hash_table *table)
{
    int i;
    for(i=0;i<HASH_SIZE;i++)
    {
        Main_node *temp=table->head[i];
        while(temp!=NULL)
        {
            Main_node *del=temp;
            temp=temp->link;
            Sub_node *sub=del->sub_link;
            while(sub!=NULL)
            {
                Sub_node *sub_del=sub;
                sub=sub->link;
                free(sub_del);
            }
            free(del);
        }
        table->head[i]=NULL;
    }
}
