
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

void insertFront(int value)
{
    struct node *newnode;

    newnode = (struct node *)malloc(sizeof(struct node));

    if (newnode == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }

    newnode->data = value;

    newnode->next = head->next;
    newnode->prev = head;

    head->next->prev = newnode;
    head->next = newnode;
}

void insertRear(int value)
{
    struct node *newnode;

    newnode = (struct node *)malloc(sizeof(struct node));

    if (newnode == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }

    newnode->data = value;

    newnode->next = head;
    newnode->prev = head->prev;

    head->prev->next = newnode;
    head->prev = newnode;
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

void searchKey()
{
    struct node *temp;
    int key, pos = 1, found = 0;

    printf("Enter key: ");
    scanf("%d", &key);

    temp = head->next;

    while (temp != head)
    {
        if (temp->data == key)
        {
            printf("Key found at position %d\n", pos);
            found = 1;
            break;
        }

        temp = temp->next;
        pos++;
    }

    if (found == 0)
        printf("Key not found\n");
}

int main()
{
    int choice, value;

    initialize();

    while (1)
    {
        printf("\n1. Insert Front");
        printf("\n2. Insert Rear");
        printf("\n3. Delete by Position");
        printf("\n4. Search by Key");
        printf("\n5. Display");
        printf("\n0. Exit");

        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter value: ");
                scanf("%d", &value);

                insertFront(value);
                display();
                break;

            case 2:
                printf("Enter value: ");
                scanf("%d", &value);

                insertRear(value);
                display();
                break;

            case 3:
                deletePos();
                display();
                break;

            case 4:
                searchKey();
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
