
#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *next;
};

struct node *head = NULL;

void display()
{
    struct node *temp;

    temp = head;

    printf("List: ");

    while (temp != NULL)
    {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }

    printf("NULL\n");
}

void insertPos(int value)
{
    struct node *newnode, *temp;
    int pos, i;

    newnode = (struct node *)malloc(sizeof(struct node));

    if (newnode == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }

    printf("Enter position: ");
    scanf("%d", &pos);

    if (pos < 1)
    {
        printf("Invalid position\n");
        free(newnode);
        return;
    }

    newnode->data = value;

    if (pos == 1)
    {
        newnode->next = head;
        head = newnode;
        return;
    }

    temp = head;

    for (i = 1; i < pos - 1 && temp != NULL; i++)
        temp = temp->next;

    if (temp == NULL)
    {
        printf("Invalid position\n");
        free(newnode);
        return;
    }

    newnode->next = temp->next;
    temp->next = newnode;
}

void deleteFront()
{
    struct node *temp;

    if (head == NULL)
    {
        printf("List is empty\n");
        return;
    }

    temp = head;
    head = head->next;

    free(temp);
}

void deleteRear()
{
    struct node *temp, *prev;

    if (head == NULL)
    {
        printf("List is empty\n");
        return;
    }

    temp = head;

    if (head->next == NULL)
    {
        free(head);
        head = NULL;
        return;
    }

    while (temp->next != NULL)
    {
        prev = temp;
        temp = temp->next;
    }

    prev->next = NULL;
    free(temp);
}

void searchValue()
{
    struct node *temp;
    int key, pos = 1, found = 0;

    printf("Enter value to search: ");
    scanf("%d", &key);

    temp = head;

    while (temp != NULL)
    {
        if (temp->data == key)
        {
            printf("Item found at position %d\n", pos);
            found = 1;
            break;
        }

        temp = temp->next;
        pos++;
    }

    if (found == 0)
        printf("Item not found\n");
}

int main()
{
    int choice, value;

    while (1)
    {
        printf("\n1. Insert by Position");
        printf("\n2. Delete Rear");
        printf("\n3. Delete Front");
        printf("\n4. Search by Value");
        printf("\n5. Display");
        printf("\n0. Exit");

        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter value: ");
                scanf("%d", &value);

                insertPos(value);
                display();
                break;

            case 2:
                deleteRear();
                display();
                break;

            case 3:
                deleteFront();
                display();
                break;

            case 4:
                searchValue();
                display();
                break;

            case 5:
                display();
                break;

            case 0:
            {
                struct node *temp, *nextnode;

                temp = head;

                while (temp != NULL)
                {
                    nextnode = temp->next;
                    free(temp);
                    temp = nextnode;
                }

                return 0;
            }

            default:
                printf("Invalid choice\n");
        }
    }
}
