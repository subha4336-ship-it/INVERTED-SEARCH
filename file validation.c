#include "header.h"

/* Validate file */
int validate_file(char *filename, Slist **head)
{
    FILE *fptr;

    /* Check .txt extension */
    char *ptr = strrchr(filename, '.');
    if (ptr == NULL || strcmp(ptr, ".txt") != 0)
    {
        printf("ERROR: %s is not a .txt file\n", filename);
        return FAILURE;
    }

    /* File existence */
    fptr = fopen(filename, "r");
    if (fptr == NULL)
    {
        printf("ERROR: %s file not found\n", filename);
        return FAILURE;
    }

    /* Empty file check */
    fseek(fptr, 0, SEEK_END);
    if (ftell(fptr) == 0)
    {
        printf("ERROR: %s is empty file\n", filename);
        fclose(fptr);
        return FAILURE;
    }
    fclose(fptr);

    /* Duplicate check */
    if (check_duplicate(*head, filename) == FAILURE)
    {
        printf("WARNING: %s is duplicate file\n", filename);
        return FAILURE;
    }

    /* Insert into SLL */
    insert_at_last(head, filename);
    printf("INFO: %s added successfully\n", filename);

    return SUCCESS;
}

/* Check duplicate */
int check_duplicate(Slist *head, char *filename)
{
    while (head)
    {
        if (strcmp(head->filename, filename) == 0)
            return FAILURE;
        head = head->link;
    }
    return SUCCESS;
}

/* Insert at last */
int insert_at_last(Slist **head, char *filename)
{
    Slist *new = malloc(sizeof(Slist));
    if (!new)
        return FAILURE;

    strcpy(new->filename, filename);
    new->link = NULL;

    if (*head == NULL)
    {
        *head = new;
        return SUCCESS;
    }

    Slist *temp = *head;
    while (temp->link)
        temp = temp->link;

    temp->link = new;
    return SUCCESS;
}