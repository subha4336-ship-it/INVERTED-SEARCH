#include "header.h"

// Function to display the contents of the database
void display_database(m_list* hash_t[])
{
    // Print table header
    printf("\n+===========+====================+================+====================+================+\n");
    printf("|   INDEX   |        WORD        |   FILE COUNT   |     FILE NAME      |   WORD COUNT   |\n");
    printf("+===========+====================+================+====================+================+\n");

    // Loop through each index of the hash table
    for (int i = 0; i < HASH_SIZE; i++)
    {
        // Pointer to traverse main linked list at each index
        m_list *m_temp = hash_t[i];

        // Traverse all main nodes at this index
        while (m_temp != NULL)
        {
            int count = 0;   // Used to format first and subsequent sub-node printing

            // Print index, word, and number of files
            printf("|%6d     |%-20s|%8d        |",
                   i, m_temp->word, m_temp->file_count);

            // Pointer to traverse sub linked list (file details)
            s_list *s_temp = m_temp->s_link;

            // Traverse all sub nodes of the current word
            while (s_temp != NULL)
            {
                // Print first file details in the same row
                if (count == 0)
                {
                    printf("%-20s|%8d        |\n",
                           s_temp->filename, s_temp->word_count);
                }
                // Print remaining file details in new rows
                else
                {
                    printf("|%49s|%-20s|%8d        |\n",
                           " ", s_temp->filename, s_temp->word_count);
                }

                // Move to next sub node
                s_temp = s_temp->s_link;
                count = 1;
            }

            // Print separator line after each word entry
            printf("+-----------+--------------------+----------------+--------------------+----------------+\n");

            // Move to next main node
            m_temp = m_temp->m_link;
        }
    }
}