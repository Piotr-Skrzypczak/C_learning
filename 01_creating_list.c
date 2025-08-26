#include <stdio.h>

struct Node // in C struct is only empty structure/declaration, fileds can not have an values
{
    int val;
    struct Node *next;
    struct Node *prev;
};

int main()
{
    struct Node n1 = {10, NULL, NULL};
    struct Node n2 = {20, NULL, NULL};
    struct Node n3 = {30, NULL, NULL};

    n1.next = &n2;

    n2.prev = &n1;
    n2.next = &n3;

    n3.prev = &n2;

    printf("value 1 %d\n", n1.val);
    printf("value 2 %d\n", n2.val);
    printf("value 3 %d\n", n3.val);

    struct Node *current = &n1;
    while (current != NULL)
    {
        printf("value next: %d\n", current->val);
        current = current->next;
    }

    current = &n3;
    while (current != NULL)
    {
        printf("value prev: %d\n", current->val);
        current = current->prev;
    }

    return 0;
}