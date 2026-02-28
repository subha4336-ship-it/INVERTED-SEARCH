#include <stdio.h>
#include <string.h>
#include "header.h"

// Function to save inverted index database into backup file
int save_database(m_list *hash_t[])
{
    char filename[50];               // Backup file name

    // Read file name from user
    printf("Enter the file name: ");
    scanf("%s", filename);

    // Validate file extension
    char *ext = strchr(filename, '.');
    if (ext == NULL || strcmp(ext, ".txt") != 0)
    {
        printf("Invalid extension\n");
        return FAILURE;
    }

    // Open file in write mode
    FILE *fp = fopen(filename, "w");
    if (fp == NULL)
    {
        printf("Unable to open the file %s\n", filename);
        return FAILURE;
    }

    // Traverse hash table
    for (int i = 0; i < HASH_SIZE; i++)
    {
        // Skip empty index
        if (hash_t[i] == NULL)
            continue;

        // Traverse main nodes
        m_list *m_temp = hash_t[i];
        while (m_temp != NULL)
        {
            // Write index, word and file count
            fprintf(fp, "#%d;%s;%d;", i, m_temp->word, m_temp->file_count);

            // Traverse sub nodes
            s_list *s_temp = m_temp->s_link;
            while (s_temp != NULL)
            {
                // Write filename and word count
                fprintf(fp, "%s;%d;", s_temp->filename, s_temp->word_count);
                s_temp = s_temp->s_link;
            }

            // End of one main node entry
            fprintf(fp, "#\n");
            m_temp = m_temp->m_link;
        }
    }

    fclose(fp);                      // Close backup file
    printf("Database saved successfully inside %s\n", filename);
    return SUCCESS;
}