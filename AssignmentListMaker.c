#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "FileLib.h"
#include "ListLib.h"

int main(int argc, char *argv[])
{
    char name[20];
    char dueDate[9];
    char course[4];
    char level[7];
    int totalAssignments = 0;
    int response;
    int lastIndex;
    NODE *LinkedListHead = NULL;
    printf("Welcome to the Assignment List Maker\n");
    FILE *ALFile = OpenFile(argc, argv, &totalAssignments, &LinkedListHead);
    FILE *DetailFile = OpenFile(argc, argv, &totalAssignments, &LinkedListHead);
    printf("How would you like to use your file? (1 for adding an assignment to the list, 2 for removing an assignment from the list, or 0 to quit): ");
    scanf("%d", &response);
    getchar();
    while(response)
    {
        if(response == 1)
        {
            printf("What is the name of the assignment?: ");
            fgets(name, sizeof(name), stdin);
            lastIndex = strlen(name) - 1;
            if(name[lastIndex] == '\n')
            {
                name[lastIndex] = '\0';
            }
            printf("What course is the assignment from? (First three letters of course) EX: (Course: Object-Oriented Programming.  Type out: Obj): ");
            fgets(course, sizeof(course), stdin);
            getchar();
            printf("When is the assignment due? (EX: 11/14/26): ");
            fgets(dueDate, sizeof(dueDate), stdin);
            getchar();
            printf("How difficult is the assignment? (Accepted answers: Easy, Medium, Hard): ");
            fgets(level, sizeof(level), stdin);
            lastIndex = strlen(level) - 1;
            if(level[lastIndex] == '\n')
            {
                level[lastIndex] = '\0';
            }
            if(strcmp(level, "Easy") && strcmp(level, "Medium") && strcmp(level, "Hard"))
            {
                while(strcmp(level, "Easy") && strcmp(level, "Medium") && strcmp(level, "Hard"))
                {
                    printf("Wrong answer, try again: ");
                    fgets(level, sizeof(level), stdin);
                    lastIndex = strlen(level) - 1;
                    if(level[lastIndex] == '\n')
                    {
                        level[lastIndex] = '\0';
                    }
                }
            }
            addAssignmentToList(name, course, dueDate, level, &LinkedListHead, &totalAssignments);
        }
        else if(response == 2)
        {
            printf("What is the name of the assignment?: ");
            fgets(name, sizeof(name), stdin);
            lastIndex = strlen(name) - 1;
            if(name[lastIndex] == '\n')
            {
                name[lastIndex] = '\0';
            }
            removeAssignmentFromList(name, &LinkedListHead, &totalAssignments);
        }
        printf("You now have %d assignments left\n", totalAssignments);
        printf("Is there anything else you need? (1 for add, 2 for remove, 0 to quit): ");
        scanf("%d", &response);
        getchar();
    }
    printf("Thank you for using the List Maker\n");
    PrintLinkedListIntoFile(ALFile, &LinkedListHead);
    clearLinkedList(&LinkedListHead);
    fprintf(DetailFile, "Key: Name|Course|DueDate|Difficulty\n\n");
    fprintf(DetailFile, "Total Assignments: %d", totalAssignments);
    fclose(ALFile);
    fclose(DetailFile);
    return 0;
}