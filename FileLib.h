#include "ListLib.h"
#ifndef _FILELIB_H
#define _FILELIB_H

FILE *OpenFile(int argc, char *argv[], int *totalAssignments, NODE **LinkedListHead);
void ReadFileIntoLinkedList(FILE *ALFile, int *totalAssignments, NODE **LinkedListHead);
void PrintLinkedListIntoFile(FILE *ALFile, NODE **LinkedListHead);

#endif