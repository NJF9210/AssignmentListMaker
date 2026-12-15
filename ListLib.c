#include "ListLib.h"

void addAssignmentToList(char name[], char course[], char dueDate[], char level[], NODE **LinkedListHead, int *totalAssignments)
{
    NODE *NewNode, *TempPtr;
    NewNode = malloc(sizeof(NODE));
    NewNode->name = malloc(strlen(name) + 1);
    NewNode->course = malloc(strlen(course) + 1);
    NewNode->dueDate = malloc(strlen(dueDate) + 1);
    NewNode->level = malloc(strlen(level) + 1);
    NewNode->next_ptr = NULL;
    strcpy(NewNode->name, name);
    strcpy(NewNode->course, course);
    strcpy(NewNode->dueDate, dueDate);
    strcpy(NewNode->level, level);
    if(*LinkedListHead == NULL)
    {
        *LinkedListHead = NewNode;
        (*totalAssignments)++;
    }
    else
    {
        TempPtr = malloc(sizeof(NODE));
        TempPtr = *LinkedListHead;
        while(TempPtr->next_ptr != NULL)
        {
            TempPtr = TempPtr->next_ptr;
        }
        TempPtr->next_ptr = NewNode;
        (*totalAssignments)++;
    }
}

void removeAssignmentFromList(char name[], NODE **LinkedListHead, int *totalAssignments)
{
    NODE *PrevNode, *TempPtr;
    PrevNode = NULL;
    TempPtr = *LinkedListHead;
    while(TempPtr != NULL && strcmp(name, TempPtr->name))
    {
        PrevNode = TempPtr;
        TempPtr = TempPtr->next_ptr;
    }
    if(TempPtr == NULL)
    {
        printf("There is no assignment with that name. Try again\n\n");
    }
    else if(TempPtr == *LinkedListHead)
    {
        *LinkedListHead = TempPtr->next_ptr;
        free(TempPtr);
        (*totalAssignments)--;
    }
    else
    {
        PrevNode->next_ptr = TempPtr->next_ptr;
        free(TempPtr);
        (*totalAssignments)--;
    }
}

void clearLinkedList(NODE **LinkedListHead)
{
    if(*LinkedListHead == NULL)
    {
        return;
    }
    NODE *TempPtr = *LinkedListHead;
    while(*LinkedListHead != NULL)
    {
        *LinkedListHead = TempPtr->next_ptr;
        free(TempPtr->name);
        free(TempPtr->course);
        free(TempPtr->dueDate);
        free(TempPtr->level);
        free(TempPtr);
        TempPtr = *LinkedListHead;
    }
}