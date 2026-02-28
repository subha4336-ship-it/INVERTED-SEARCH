#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SUCCESS 0
#define FAILURE -1
#define HASH_SIZE 27
#define WORD_SIZE 50

/* -------- File list -------- */
typedef struct node
{
    char filename[50];
    struct node *link;
} Slist;

/* -------- Sub Node -------- */
typedef struct sub_node
{
    char filename[50];
    int word_count;
    struct sub_node *s_link;
} s_list;

/* -------- Main Node -------- */
typedef struct main_node
{
    char word[50];
    int file_count;
    s_list *s_link;
    struct main_node *m_link;
} m_list;

/* -------- Function Prototypes -------- */
int validate_file(char *filename, Slist **head);
int check_duplicate(Slist *head, char *filename);
int insert_at_last(Slist **head, char *filename);

int create_database(m_list *hash[], Slist *file_head);
void display_database(m_list *hash[]);
int save_database(m_list *hash[]);
int update_database(m_list *hash[], char *backup_file);

int is_file_present_db(m_list *hash[], char *filename);
void to_lower_case(char *word);
int create_main_node(m_list **head, char *word, char *filename);

#endif