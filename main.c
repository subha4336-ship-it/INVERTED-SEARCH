#include <stdio.h>
#include "header.h"

int main(int argc, char *argv[])
{
    m_list *hash_table[HASH_SIZE];   // Hash table (array of main node pointers)
    Slist *file_head = NULL;         // File list head
    int choice;                      // Menu choice

    // Initialize hash table
    for (int i = 0; i < HASH_SIZE; i++)
    {
        hash_table[i] = NULL;
    }

    // Infinite menu loop
    while (1)
    {
        printf("\n----- MENU -----\n");
        printf("1. Create Database\n");
        printf("2. Display Database\n");
        printf("3. Update Database\n");
        printf("4. Save Database\n");
        printf("5. Exit\n");
        printf("----------------\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                // Validate input files and create file list
                for (int i = 1; i < argc; i++)
                {
                    validate_file(argv[i], &file_head);
                }

                // Create database using file list
                if (create_database(hash_table, file_head) == SUCCESS)
                    printf("Database created successfully\n");
                else
                    printf("Database creation failed\n");
                break;

            case 2:
                // Display database
                display_database(hash_table);
                break;

            case 3:
                // Update database from backup file
                if (update_database(hash_table, "backup.txt") == SUCCESS)
                    printf("Database updated successfully\n");
                else
                    printf("Database update failed\n");
                break;

            case 4:
                // Save database into backup file
                if (save_database(hash_table) == SUCCESS)
                    printf("Database saved successfully\n");
                else
                    printf("Database save failed\n");
                break;

            case 5:
                // Exit program
                printf("Exiting program...\n");
                return 0;

            default:
                // Invalid menu choice
                printf("Invalid choice\n");
        }
    }
}