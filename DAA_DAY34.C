
#include <stdio.h>
#include <stdlib.h>

// Structure of a linked list node
struct Node
{
    int data;
    struct Node *next;
};

// Function to create a new node
struct Node* createNode(int value)
{
    struct Node *newnode;

    newnode = (struct Node*)malloc(sizeof(struct Node));

    newnode->data = value;
    newnode->next = NULL;

    return newnode;
}

// Function to display linked list
void display(struct Node *head)
{
    struct Node *temp = head;

    while(temp != NULL)
    {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }

    printf("NULL\n");
}

// Function to remove N-th node from end
struct Node* removeNthFromEnd(struct Node *head, int n)
{
    struct Node dummy;
    struct Node *temp, *forward;

    dummy.next = head;

    temp = &dummy;
    forward = &dummy;

    // Move forward pointer n+1 steps
    for(int i = 0; i <= n; i++)
    {
        if(forward == NULL)
        {
            printf("Invalid N value.\n");
            return head;
        }

        forward = forward->next;
    }

    // Move both pointers together
    while(forward != NULL)
    {
        temp = temp->next;
        forward = forward->next;
    }

    // Delete the required node
    struct Node *del = temp->next;

    temp->next = del->next;

    free(del);

    return dummy.next;
}

int main()
{
    struct Node *head = NULL;
    struct Node *newnode, *last = NULL;

    int n, size, value;

    printf("Enter number of nodes: ");
    scanf("%d", &size);

    if(size <= 0)
    {
        printf("List is empty.\n");
        return 0;
    }

    printf("Enter node values: ");

    for(int i = 0; i < size; i++)
    {
        scanf("%d", &value);

        newnode = createNode(value);

        if(head == NULL)
        {
            head = newnode;
            last = newnode;
        }
        else
        {
            last->next = newnode;
            last = newnode;
        }
    }

    printf("Enter N: ");
    scanf("%d", &n);

    printf("Original Linked List:\n");
    display(head);

    if(n <= 0)
    {
        printf("Invalid N value.\n");
    }
    else
    {
        head = removeNthFromEnd(head, n);

        printf("Updated Linked List:\n");
        display(head);
    }

    // Free remaining nodes
    while(head != NULL)
    {
        temp = head;
        head = head->next;
        free(temp);
    }

    return 0;
}
