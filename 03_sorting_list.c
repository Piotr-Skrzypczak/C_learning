// bubble sort
// only for learning pourpose - pointer manipulating during sorting can be not safe.

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

struct Node
{
    int val;
    struct Node *next;
    struct Node *prev;
};

struct Node *generate_list(int n)
{
    if (n <= 0)
    {
        return NULL;
    }
    struct Node *startNode = malloc(sizeof(struct Node));
    startNode->next = NULL;
    startNode->prev = NULL;
    startNode->val = rand() % 100;

    struct Node *prevNode;
    prevNode = startNode;
    for (int i = 1; i < n; i++)
    {
        struct Node *newNode = malloc(sizeof(struct Node));
        newNode->val = rand() % 100;
        newNode->next = NULL;
        newNode->prev = prevNode;
        prevNode->next = newNode;
        prevNode = newNode;
    }
    return startNode;
}

void print_list(struct Node *startNode)
{
    struct Node *currentNode = startNode;
    while (currentNode != NULL)
    {
        printf("Node value: %d\n", currentNode->val);
        currentNode = currentNode->next;
    }
}

void sorting_list(struct Node **startNode)
// bubble sort
{
    int swapped = 1;
    while (swapped == 1)
    {
        swapped = 0;
        struct Node *currentNode = *startNode;
        while (currentNode->next != NULL)
        {

            if (currentNode->val < currentNode->next->val)
            {
                struct Node *after = currentNode->next;
                struct Node *before = currentNode->prev;
                if (before)
                {
                    before->next = after;
                    before->next->prev = before;
                }
                else
                {
                    *startNode = after;
                    (*startNode)->prev = currentNode->prev;
                }
                currentNode->next = after->next;
                if (after->next != NULL)
                    currentNode->next->prev = currentNode;

                after->next = currentNode;
                if (after->next != NULL)
                    after->next->prev = after;

                swapped = 1;
                currentNode = currentNode->prev;
            }
            else
            {
                currentNode = currentNode->next;
            }
        }
    }
}

void free_list(struct Node *startNode)
{
    struct Node *currentNode = startNode;
    struct Node *tempNode;
    while (currentNode != NULL)
    {
        tempNode = currentNode->next;
        free(currentNode);
        currentNode = tempNode;
    }
}

int main()
{
    int n = 10; // length of list
    struct Node *startNode = generate_list(n);
    print_list(startNode);
    printf("---------------------\n");
    sorting_list(&startNode);
    printf("---------------------\n");
    print_list(startNode);
    free_list(startNode);

    return 0;
}
