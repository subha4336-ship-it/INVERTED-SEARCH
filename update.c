#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "header.h"

// Function to update database from backup file
int update_database(m_list *hash[], char *backup_file)
{
    // Validate file extension
    char *ext = strchr(backup_file, '.');
    if (ext == NULL || strcmp(ext, ".txt") != 0)
    {
        printf("Invalid extension\n");
        return FAILURE;
    }

    // Open backup file in read mode
    FILE *fp = fopen(backup_file, "r");
    if (fp == NULL)
    {
        printf("%s file doesn't exist\n", backup_file);
        return FAILURE;
    }

    char line[300];                      // Buffer to store each line

    // Read line by line from backup file
    while (fgets(line, sizeof(line), fp) != NULL)
    {
        int len = strlen(line);          // Length of line

        // Remove newline character
        if (line[len - 1] == '\n')
        {
            line[len - 1] = '\0';
            len--;
        }

        // Validate start and end marker
        if (line[0] != '#' || line[len - 1] != '#')
            continue;

        char *token;

        // Extract index
        token = strtok(line, "#;");
        int index = atoi(token);

        // Extract word
        token = strtok(NULL, "#;");

        // Create main node
        m_list *m_new = malloc(sizeof(m_list));
        if (m_new == NULL)
            return FAILURE;

        strcpy(m_new->word, token);
        m_new->m_link = NULL;
        m_new->s_link = NULL;

        // Extract file count
        token = strtok(NULL, "#;");
        m_new->file_count = atoi(token);

        s_list *s_prev = NULL;           // Previous sub node pointer

        // Create sub nodes
        for (int i = 0; i < m_new->file_count; i++)
        {
            s_list *s_new = malloc(sizeof(s_list));
            if (s_new == NULL)
                return FAILURE;

            // Extract filename
            token = strtok(NULL, "#;");
            strcpy(s_new->filename, token);

            // Extract word count
            token = strtok(NULL, "#;");
            s_new->word_count = atoi(token);

            s_new->s_link = NULL;

            // Link sub nodes
            if (m_new->s_link == NULL)
                m_new->s_link = s_new;
            else
                s_prev->s_link = s_new;

            s_prev = s_new;
        }

        // Insert main node into hash table
        if (hash[index] == NULL)
        {
            hash[index] = m_new;
        }
        else
        {
            m_list *m_temp = hash[index];

            // Traverse to last main node
            while (m_temp->m_link != NULL)
            {
                m_temp = m_temp->m_link;
            }

            m_temp->m_link = m_new;      // Insert at end
        }
    }

    fclose(fp);                          // Close backup file
    return SUCCESS;
}