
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
    newnode->next = NULL;

    if (head == NULL || value < head->data)
    {
        newnode->next = head;
        head = newnode;
    }
    else
    {
        temp = head;

        while (temp->next != NULL &&
               temp->next->data <= value)
        {
            temp = temp->next;
        }

        newnode->next = temp->next;
        temp->next = newnode;
    }
}

void deletePos()
{
    struct node *temp, *prev;
    int pos, i;

    if (head == NULL)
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

    temp = head;

    if (pos == 1)
    {
        head = head->next;
        free(temp);
        return;
    }

    prev = NULL;

    for (i = 1; i < pos && temp != NULL; i++)
    {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL)
    {
        printf("Invalid position\n");
        return;
    }

    prev->next = temp->next;
    free(temp);
}

void searchKey()
{
    struct node *temp;
    int key, pos = 1, found = 0;

    printf("Enter key: ");
    scanf("%d", &key);

    temp = head;

    while (temp != NULL)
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

void deleteKey()
{
    struct node *temp, *prev;
    int key;

    if (head == NULL)
    {
        printf("List is empty\n");
        return;
    }

    printf("Enter key: ");
    scanf("%d", &key);

    temp = head;
    prev = NULL;

    while (temp != NULL && temp->data != key)
    {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL)
    {
        printf("Key not found\n");
        return;
    }

    if (prev == NULL)
        head = head->next;
    else
        prev->next = temp->next;

    free(temp);
}

int main()
{
    int choice, value;

    while (1)
    {
        printf("\n1. Insert by order");
        printf("\n2. Delete by position");
        printf("\n3. Search by key");
        printf("\n4. Delete by key");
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
                searchKey();
                display();
                break;

            case 4:
                deleteKey();
                display();
                break;

            case 5:
                display();
                break;

            case 0:
                return 0;

            default:
                printf("Invalid choice\n");
        }
    }
}
