#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int val;
    struct Node *next;
    struct Node *prev;
};

void print_list(struct Node *startNode)
{
    struct Node *currentNode = startNode;
    while (currentNode != NULL)
    {
        printf("Node value: %d\n", currentNode->val);
        currentNode = currentNode->next;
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
    struct Node *current = malloc(sizeof(struct Node)); // This is stored on the heap (dynamic memory). It lives until I call free/delete. The heap is a large memory area – larger than the stack.
    current->val = 0;
    current->next = NULL;
    current->prev = NULL;
    // struct Node *firstelem = current; //firstelem points to the first element of the list. It is on the stack – static memory.

    struct Node *headNode = current;
    // creating list
    for (int i = 1; i < 10; i++)
    {
        struct Node *new = malloc(sizeof(struct Node));
        new->val = i * 10;
        new->next = NULL;
        new->prev = current;
        current->next = new;
        current = current->next;
    };
    print_list(headNode);
    printf("----------------------\n");

    // delete every second element of list
    int temp = 0;
    current = headNode;
    while (current != NULL)
    {
        struct Node *node_next = current->next;
        if (temp % 2 == 1)
        {
            if (current->prev != NULL)
                current->prev->next = current->next;
            else
                headNode = current->next;

            if (current->next != NULL)
                current->next->prev = current->prev;

            free(current);
        }
        current = node_next;
        temp++;
    }

    print_list(headNode);
    printf("----------------------\n");

    // added element in specific place in list (depends on n value)
    int n = 2;
    int iter = 0;
    struct Node *start = headNode;
    while (start != NULL)
    {
        if (iter == n)
        {
            struct Node *newNode = malloc(sizeof(struct Node));
            newNode->next = NULL;
            newNode->prev = NULL;
            newNode->val = 25;

            if (start->next)
            {
                newNode->next = start->next;
                start->next->prev = newNode;
                newNode->prev = start;
                start->next = newNode;
            }
            else
            {
                newNode->prev = start;
                start->next = newNode;
            }
        }
        iter++;
        start = start->next;
    }

    print_list(headNode);
    printf("----------------------\n");

    free_list(headNode);
    return 0;
}
