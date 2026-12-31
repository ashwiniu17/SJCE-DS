
#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *prev;
    struct node *next;
};

struct node *head;

void initialize()
{
    head = (struct node *)malloc(sizeof(struct node));

    if (head == NULL)
    {
        printf("Memory allocation failed\n");
        exit(1);
    }

    head->next = head;
    head->prev = head;
}

void display()
{
    struct node *temp;

    temp = head->next;

    printf("List: ");

    while (temp != head)
    {
        printf("%d <-> ", temp->data);
        temp = temp->next;
    }

    printf("HEAD\n");
}

void insertOrder(int value)
{
    struct node *newnode, *temp;

    newnode = (struct node *)malloc(sizeof(struct node));

    if (newnode == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }

    newnode->data = value;

    temp = head->next;

    while (temp != head && temp->data <= value)
        temp = temp->next;

    newnode->next = temp;
    newnode->prev = temp->prev;

    temp->prev->next = newnode;
    temp->prev = newnode;
}

void deletePos()
{
    struct node *temp;
    int pos, i;

    if (head->next == head)
    {
        printf("List is empty\n");
        return;
    }

    printf("Enter position: ");
    scanf("%d", &pos);

    if (pos < 1)
    {
        printf("Invalid position\n");
        return;
    }

    temp = head->next;

    for (i = 1; i < pos && temp != head; i++)
        temp = temp->next;

    if (temp == head)
    {
        printf("Invalid position\n");
        return;
    }

    temp->prev->next = temp->next;
    temp->next->prev = temp->prev;

    free(temp);
}

void deleteKey()
{
    struct node *temp;
    int key;

    if (head->next == head)
    {
        printf("List is empty\n");
        return;
    }

    printf("Enter key: ");
    scanf("%d", &key);

    temp = head->next;

    while (temp != head && temp->data != key)
        temp = temp->next;

    if (temp == head)
    {
        printf("Key not found\n");
        return;
    }

    temp->prev->next = temp->next;
    temp->next->prev = temp->prev;

    free(temp);
}

void searchPos()
{
    struct node *temp;
    int pos, i;

    printf("Enter position: ");
    scanf("%d", &pos);

    if (pos < 1)
    {
        printf("Invalid position\n");
        return;
    }

    temp = head->next;

    for (i = 1; i < pos && temp != head; i++)
        temp = temp->next;

    if (temp == head)
        printf("Invalid position\n");
    else
        printf("Element = %d\n", temp->data);
} 

int main()
{
    int choice, value;

    initialize();

    while (1)
    {
        printf("\n1. Insert by order");
        printf("\n2. Delete by position");
        printf("\n3. Delete by key");
        printf("\n4. Search by position");
        printf("\n5. Display");
        printf("\n0. Exit");

        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter value: ");
                scanf("%d", &value);

                insertOrder(value);
                display();
                break;

            case 2:
                deletePos();
                display();
                break;

            case 3:
                deleteKey();
                display();
                break;

            case 4:
                searchPos();
                display();
                break;

            case 5:
                display();
                break;

            case 0:
            {
                struct node *temp, *nextnode;

                temp = head->next;

                while (temp != head)
                {
                    nextnode = temp->next;
                    free(temp);
                    temp = nextnode;
                }

                free(head);
                return 0;
            }

            default:
                printf("Invalid choice\n");
        }
    }
}
