/*
Q2. (b) Reverse complete groups of size k in a singly linked list.
If the final group has fewer than k nodes, leave it unchanged.
The reversal uses O(1) auxiliary space.
*/
#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *next;
};

struct Node *createNode(int value)
{
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    if (newNode == NULL)
        return NULL;

    newNode->data = value;
    newNode->next = NULL;
    return newNode;
}

void display(struct Node *head)
{
    while (head != NULL)
    {
        printf("%d ", head->data);
        head = head->next;
    }
    printf("\n");
}

struct Node *reverseK(struct Node *head, int k)
{
    if (k <= 1 || head == NULL)
        return head;

    struct Node dummy;
    dummy.next = head;
    struct Node *groupPrev = &dummy;

    while (1)
    {
        /* Find the kth node. If it does not exist, leave this
           incomplete final group unchanged. */
        struct Node *kth = groupPrev;
        int i;
        for (i = 0; i < k && kth != NULL; i++)
            kth = kth->next;

        if (kth == NULL)
            break;

        struct Node *groupNext = kth->next;
        struct Node *prev = groupNext;
        struct Node *cur = groupPrev->next;

        /* Reverse exactly k links. */
        while (cur != groupNext)
        {
            struct Node *nextNode = cur->next;
            cur->next = prev;
            prev = cur;
            cur = nextNode;
        }

        struct Node *oldGroupHead = groupPrev->next;
        groupPrev->next = kth;
        groupPrev = oldGroupHead;
    }

    return dummy.next;
}

void freeList(struct Node *head)
{
    while (head != NULL)
    {
        struct Node *nextNode = head->next;
        free(head);
        head = nextNode;
    }
}

int main()
{
    int n, i, value, k;
    struct Node *head = NULL;
    struct Node *tail = NULL;

    printf("Enter number of nodes: ");
    if (scanf("%d", &n) != 1 || n < 0)
    {
        printf("Invalid number of nodes.\n");
        return 0;
    }

    printf("Enter elements:\n");
    for (i = 0; i < n; i++)
    {
        struct Node *newNode;
        if (scanf("%d", &value) != 1)
        {
            printf("Invalid input.\n");
            freeList(head);
            return 0;
        }

        newNode = createNode(value);
        if (newNode == NULL)
        {
            printf("Memory allocation failed.\n");
            freeList(head);
            return 0;
        }

        if (head == NULL)
        {
            head = newNode;
            tail = newNode;
        }
        else
        {
            tail->next = newNode;
            tail = newNode;
        }
    }

    printf("Enter value of k: ");
    if (scanf("%d", &k) != 1 || k <= 0)
    {
        printf("Group size k must be positive.\n");
        freeList(head);
        return 0;
    }

    head = reverseK(head, k);

    printf("Modified List:\n");
    display(head);

    freeList(head);
    return 0;
}
