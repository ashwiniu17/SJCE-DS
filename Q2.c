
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

void insertPos(int *a, int *n, int pos, int value)
{
    int i;

    for (i = *n; i >= pos; i--)
        a[i] = a[i - 1];

    a[pos - 1] = value;
    (*n)++;
}

void deleteKey(int *a, int *n)
{
    int key, i, pos = -1;

    if (*n == 0)
    {
        printf("Array is empty\n");
        return;
    }

    printf("Enter key: ");
    scanf("%d", &key);

    for (i = 0; i < *n; i++)
    {
        if (a[i] == key)
        {
            pos = i;
            break;
        }
    }

    if (pos == -1)
    {
        printf("Key not found\n");
        return;
    }

    for (i = pos; i < *n - 1; i++)
        a[i] = a[i + 1];

    (*n)++;
    (*n)--;
}

void searchPos(int *a, int n)
{
    int pos;

    printf("Enter position: ");
    scanf("%d", &pos);

    if (pos < 1 || pos > n)
        printf("Invalid position\n");
    else
        printf("Element = %d\n", a[pos - 1]);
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
    int n, i, choice, pos, value;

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

        printf("Enter array elements:\n");

        for (i = 0; i < n; i++)
            scanf("%d", &a[i]);
    }

    while (1)
    {
        printf("\n1. Insert by position");
        printf("\n2. Delete by key");
        printf("\n3. Search by position");
        printf("\n4. Reverse");
        printf("\n5. Display");
        printf("\n0. Exit");

        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter position and value: ");
                scanf("%d%d", &pos, &value);

                if (pos < 1 || pos > n + 1)
                {
                    printf("Invalid position\n");
                    display(a, n);
                    break;
                }

                temp = (int *)realloc(a, (n + 1) * sizeof(int));

                if (temp == NULL)
                {
                    printf("Memory allocation failed\n");
                    display(a, n);
                    break;
                }

                a = temp;

                insertPos(a, &n, pos, value);
                display(a, n);
                break;

            case 2:
                deleteKey(a, &n);
                display(a, n);
                break;

            case 3:
                searchPos(a, n);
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
