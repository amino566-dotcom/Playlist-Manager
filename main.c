#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 200

typedef struct BackStack
{
    char website[MAX];
    struct BackStack *previous;
}BackStack;

typedef struct ForwardStack
{
    char website[MAX];
    struct ForwardStack *next;
}ForwardStack;

struct BackStack *BackHead = NULL;
struct ForwardStack *ForwardHead = NULL;

ForwardStack *create_Currente(char website[]){
    ForwardStack *new_webpage = malloc(sizeof(ForwardStack));
    if (new_webpage == NULL){
        printf("failed to locate the memory");
        return NULL;
    }
    strcpy(new_webpage->website, website);
    new_webpage->next = ForwardHead;
    ForwardHead = new_webpage;

    return new_webpage;
}

void pushBack(char website[])
{
    BackStack *newNode = malloc(sizeof(BackStack));

    if (newNode == NULL)
        return;

    strcpy(newNode->website, website);

    newNode->previous = BackHead;

    BackHead = newNode;
}
void back(char currentWebsite[]){
    if (BackHead == NULL){
        printf("there is no previous website.");
        return;
    }
    ForwardStack *newNode = malloc(sizeof(ForwardStack));

    if (newNode == NULL){
        printf("failed to locate in memory!");
        return;
    }
    strcpy(newNode->website, currentWebsite);
    newNode->next = ForwardHead;
    ForwardHead = newNode;

    strcpy(currentWebsite, BackHead->website);
    BackStack *temp = BackHead;
    BackHead = BackHead->previous;
    free(temp);
    
    printf("Moved back to: %s\n", currentWebsite);
}

void forward(char currentWebsite[]){
    if (ForwardHead == NULL){
        printf("the is no forward website!");
        return;
    }

    BackStack *newNode = malloc(sizeof(BackStack));
    if(newNode == NULL){
        return;
    }
    strcpy(newNode->website ,currentWebsite);
    newNode->previous = BackHead;
    BackHead = newNode;

    strcpy(currentWebsite, ForwardHead->website);
    ForwardStack *temp = ForwardHead;
    ForwardHead = ForwardHead->next;
    free(temp);

    printf("Moved forward to: %s\n", currentWebsite);
}

void displayCurrent(char currentWebsite[])
{
    printf("\nCurrent Website: %s\n", currentWebsite);
}

void clearForward()
{
    ForwardStack *temp;

    while (ForwardHead != NULL)
    {
        temp = ForwardHead;
        ForwardHead = ForwardHead->next;
        free(temp);
    }
}

void displayBack(){
    BackStack *temp = BackHead;
    if (temp == NULL)
    {
        printf("No previous websites.\n");
        return;
    }

    while (temp != NULL)
    {
        printf("%s\n", temp->website);
        temp = temp->previous;
    }
}

void displayHistory(char currentWebsite[])
{
    printf("\n========== BROWSER HISTORY ==========\n");

    printf("\nCurrent Website: %s\n", currentWebsite);

    displayBack();

    printf("\n=====================================\n");
}

int main()
{
    int choice;
    char website[MAX];

    char currentWebsite[MAX] = "Home";

    while (1)
    {
        printf("\n====== BROWSER HISTORY ======\n");
        printf("Current Website: %s\n", currentWebsite);

        printf("\n1. Visit Website");
        printf("\n2. Back");
        printf("\n3. Forward");
        printf("\n4. Display Current Website");
        printf("\n5. Display History");
        printf("\n6. Exit");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            printf("Enter website name: ");
            scanf("%199s", website);

            pushBack(currentWebsite);

            strcpy(currentWebsite, website);

            clearForward();

            printf("Website visited successfully!\n");
        }
        else if (choice == 2)
        {
            back(currentWebsite);
        }
        else if (choice == 3)
        {
            forward(currentWebsite);
        }
        else if (choice == 4)
        {
            displayCurrent(currentWebsite);
        }
        else if (choice == 5)
        {
            displayHistory(currentWebsite);
        }
        else if (choice == 6)
        {
            break;
        }
        else
        {
            printf("Enter a valid choice!\n");
        }
    }

    return 0;
}
