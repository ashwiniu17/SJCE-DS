
#include <stdio.h>
#include <stdlib.h>

void display(int *a, int n)
{
    int i;

    printf("Array: ");
    for (i = 0; i < n; i++)
        printf("%d ", a[i]);

    printf("\n");
}

void insertOrder(int *a, int *n, int value)
{
    int i, pos;

    pos = *n;

    while (pos > 0 && a[pos - 1] > value)
    {
        a[pos] = a[pos - 1];
        pos--;
    }

    a[pos] = value;
    (*n)++;
}

void deletePos(int *a, int *n)
{
    int pos, i;

    if (*n == 0)
    {
        printf("Array is empty\n");
        return;
    }

    printf("Enter position: ");
    scanf("%d", &pos);

    if (pos < 1 || pos > *n)
    {
        printf("Invalid position\n");
        return;
    }

    for (i = pos - 1; i < *n - 1; i++)
        a[i] = a[i + 1];

    (*n)--;
}

void searchKey(int *a, int n)
{
    int key, i, found = 0;

    printf("Enter key: ");
    scanf("%d", &key);

    for (i = 0; i < n; i++)
    {
        if (a[i] == key)
        {
            printf("Key found at position %d\n", i + 1);
            found = 1;
            break;
        }
    }

    if (found == 0)
        printf("Key not found\n");
}

void reverse(int *a, int n)
{
    int i, temp;

    for (i = 0; i < n / 2; i++)
    {
        temp = a[i];
        a[i] = a[n - 1 - i];
        a[n - 1 - i] = temp;
    }
}

int main()
{
    int *a = NULL, *temp;
    int n, i, choice, value, pos;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    if (n < 0)
        return 1;

    if (n > 0)
    {
        a = (int *)malloc(n * sizeof(int));

        if (a == NULL)
        {
            printf("Memory allocation failed\n");
            return 1;
        }

        printf("Enter array elements in ascending order:\n");

        for (i = 0; i < n; i++)
            scanf("%d", &a[i]);
    }

    while (1)
    {
        printf("\n1. Insert by order");
        printf("\n2. Delete by position");
        printf("\n3. Search by key");
        printf("\n4. Reverse");
        printf("\n5. Display");
        printf("\n0. Exit");

        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter value: ");
                scanf("%d", &value);

                temp = (int *)realloc(a, (n + 1) * sizeof(int));

                if (temp == NULL)
                {
                    printf("Memory allocation failed\n");
                    display(a, n);
                    break;
                }

                a = temp;

                insertOrder(a, &n, value);
                display(a, n);
                break;

            case 2:
                deletePos(a, &n);
                display(a, n);
                break;

            case 3:
                searchKey(a, n);
                display(a, n);
                break;

            case 4:
                reverse(a, n);
                display(a, n);
                break;

            case 5:
                display(a, n);
                break;

            case 0:
                free(a);
                return 0;

            default:
                printf("Invalid choice\n");
        }
    }
}
