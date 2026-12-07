
#ifndef INVERTED_H
#define INVERTED_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SUCCESS 1
#define FAILURE 0
#define HASH_SIZE 27
#define WORD_SIZE 100
#define FILE_SIZE 256

typedef struct sub_node
{
    char file_name[FILE_SIZE];
    int word_count;
    struct sub_node *link;
} Sub_node;

typedef struct main_node
{
    char word[WORD_SIZE];
    int file_count;
    struct main_node *link;
    Sub_node *sub_link;
} Main_node;

typedef struct
{
    Main_node *head[HASH_SIZE];
} Hash_table;

typedef struct file_node
{
    char file_name[FILE_SIZE];
    struct file_node *link;
} F_list;

void initialize(Hash_table *table);
int check_file_extension(char *filename);
int check_file_empty(char *filename);
int check_duplicate(F_list *head,char *filename);
int insert_last(F_list **head,char *filename);
int validate_arguments(int argc,char *argv[],F_list **f_head);
void free_file_list(F_list **head);
void create_database(Hash_table *table,F_list *head);
int insert_word(Main_node **head,char *word,char *filename);
void display_database(Hash_table *table);
void search_word(Hash_table *table);
void save_database(Hash_table *table);
int update_database(Hash_table *table);
void free_database(Hash_table *table);

#endif
