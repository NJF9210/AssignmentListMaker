#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "FileLib.h"
#include "ListLib.h"

FILE *OpenFile(int argc, char *argv[], int *totalAssignments, NODE **LinkedListHead)
{
    char filename[30];
    int index;
    char choice;
    FILE *file;
    if(argc == 3)
    {
        printf("What index do you want choose? (1, for AssignmentList.txt, or 2, for ExtraDetails.txt): ");
        scanf("%d", &index);
        if(index < 3 && index > 0)
        {
            strcpy(filename, argv[index]);
        }
        else
        {
            while(!(index < 3 && index > 0))
            {
                printf("Not a valid number response. Try again\n\n");
                scanf("%d", &index);
            }
            strcpy(filename, argv[index]);
        }
    }
    else
    {
        printf("Doesn't have three arguments\n");
        exit(0);
    }

    if(index == 2 && !(strcmp(filename, "ExtraDetails.txt")))
    {
        file = fopen(filename, "w+");
    }
    else if(index == 1 && !(strcmp(filename, "AssignmentList.txt")))
    {
        file = fopen(filename, "r");
        if(file != NULL)
        {
            ReadFileIntoLinkedList(file, totalAssignments, LinkedListHead);
            fclose(file);
            file = fopen(filename, "w+");
        }
    }
    else
    {
        printf("Wrong filenames, exiting now.\n");
        exit(0);
    }

    return file;
}

void ReadFileIntoLinkedList(FILE *ALFile, int *totalAssignments, NODE **LinkedListHead)
{
    char fileLine[100];
    char name[25];
    char course[20];
    char dueDate[9];
    char level[7];
    char *token;
    int lastIndex;
    if(ALFile == NULL)
    {
        return;
    }
    fseek(ALFile, 0, SEEK_END);
    long size = ftell(ALFile);
    if(size == 0)
    {
        printf("File is empty\n");
        return;
    }
    fseek(ALFile, 0, SEEK_SET);
    while(fgets(fileLine, sizeof(fileLine), ALFile))
    {
        lastIndex = strlen(fileLine) - 1;
        if(fileLine[lastIndex] == '\n')
        {
            fileLine[lastIndex] = '\0';
        }
        if(strlen(fileLine) == 0)
        {
            continue;
        }
        token = strtok(fileLine, "|");
        strcpy(name, token);
        token = strtok(NULL, "|");
        strcpy(course, token);
        token = strtok(NULL, "|");
        strcpy(dueDate, token);
        token = strtok(NULL, "|");
        strcpy(level, token);
        addAssignmentToList(name, course, dueDate, level, LinkedListHead, totalAssignments);
    }
}

void PrintLinkedListIntoFile(FILE *ALFile, NODE **LinkedListHead)
{
    if(*LinkedListHead == NULL)
    {
        printf("List is empty\n");
        return;
    }
    NODE *TempPtr = *LinkedListHead;
    while(TempPtr != NULL)
    {
        fprintf(ALFile, "%s|", TempPtr->name);
        fprintf(ALFile, "%s|", TempPtr->course);
        fprintf(ALFile, "%s|", TempPtr->dueDate);
        fprintf(ALFile, "%s\n", TempPtr->level);
        TempPtr = TempPtr->next_ptr;
    }
}