#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef _LIST_LIB_H
#define _LIST_LIB_H


typedef struct node
{
    char *name;
    char *course;
    char *dueDate;
    char *level;
    struct node *next_ptr;
}
NODE;

void addAssignmentToList(char Name[], char Course[], char DueDate[], char level[], NODE **LinkedListHead, int *totalAssignments);
void removeAssignmentFromList(char Name[], NODE **LinkedListHead, int *totalAssignments);
void clearLinkedList(NODE **LinkedListHead);

#endif