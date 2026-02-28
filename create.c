#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "header.h"

// Create database using list of validated files
int create_database(m_list *hash[], Slist *file_head)
{
    Slist *f_temp = file_head;   // Traverse file list

    // Process each file
    while (f_temp != NULL)
    {
        // Skip file if already present in database
        if (is_file_present_db(hash, f_temp->filename))
        {
            printf("%s skipped (already in database)\n", f_temp->filename);
            f_temp = f_temp->link;
            continue;
        }

        // Open file
        FILE *fp = fopen(f_temp->filename, "r");
        if (fp == NULL)
        {
            printf("Unable to open file %s\n", f_temp->filename);
            f_temp = f_temp->link;
            continue;
        }

        char temp_word[WORD_SIZE];   // Store each word

        // Read word by word
        while (fscanf(fp, "%s", temp_word) != EOF)
        {
            to_lower_case(temp_word);   // Convert to lowercase

            int index;
            if (temp_word[0] >= 'a' && temp_word[0] <= 'z')
                index = temp_word[0] - 'a';   // Alphabet index
            else
                index = HASH_SIZE - 1;        // Non-alphabet index

            // If bucket empty, create main node
            if (hash[index] == NULL)
            {
                create_main_node(&hash[index], temp_word, f_temp->filename);
            }
            else
            {
                int m_found = 0;
                m_list *m_temp = hash[index];

                // Traverse main list
                while (m_temp != NULL)
                {
                    // Word already exists
                    if (strcmp(m_temp->word, temp_word) == 0)
                    {
                        m_found = 1;
                        int s_found = 0;
                        s_list *s_temp = m_temp->s_link;

                        // Traverse sub list
                        while (s_temp != NULL)
                        {
                            if (strcmp(s_temp->filename, f_temp->filename) == 0)
                            {
                                s_temp->word_count++;   // Increment count
                                s_found = 1;
                                break;
                            }
                            s_temp = s_temp->s_link;
                        }

                        // New file for same word
                        if (!s_found)
                        {
                            s_list *s_new = malloc(sizeof(s_list));
                            if (s_new == NULL)
                                return FAILURE;

                            strcpy(s_new->filename, f_temp->filename);
                            s_new->word_count = 1;
                            s_new->s_link = m_temp->s_link;
                            m_temp->s_link = s_new;
                            m_temp->file_count++;
                        }
                        break;
                    }
                    m_temp = m_temp->m_link;
                }

                // Word not found → create new main node
                if (!m_found)
                {
                    create_main_node(&hash[index], temp_word, f_temp->filename);
                }
            }
        }

        fclose(fp);          // Close file
        f_temp = f_temp->link;
    }

    return SUCCESS;
}

// Create a main node and its first sub node
int create_main_node(m_list **head, char *word, char *filename)
{
    s_list *s_new = malloc(sizeof(s_list));   // Create sub node
    if (s_new == NULL)
        return FAILURE;

    strcpy(s_new->filename, filename);
    s_new->word_count = 1;
    s_new->s_link = NULL;

    m_list *m_new = malloc(sizeof(m_list));   // Create main node
    if (m_new == NULL)
        return FAILURE;

    strcpy(m_new->word, word);
    m_new->file_count = 1;
    m_new->s_link = s_new;
    m_new->m_link = *head;   // Insert at beginning

    *head = m_new;
    return SUCCESS;
}
#include "header.h"

/* Check if file already exists in database */
int is_file_present_db(m_list *hash[], char *filename)
{
    for (int i = 0; i < HASH_SIZE; i++)
    {
        m_list *m_temp = hash[i];

        while (m_temp != NULL)
        {
            s_list *s_temp = m_temp->s_link;

            while (s_temp != NULL)
            {
                if (strcmp(s_temp->filename, filename) == 0)
                {
                    return 1;   // File found
                }
                s_temp = s_temp->s_link;
            }
            m_temp = m_temp->m_link;
        }
    }
    return 0;   // File not found
}

/* Convert word to lowercase */
void to_lower_case(char *word)
{
    for (int i = 0; word[i] != '\0'; i++)
    {
        word[i] = tolower(word[i]);
    }
}