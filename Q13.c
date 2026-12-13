
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

struct Queue
{
    int *a;
    int *p;
    int front, rear, size;
};

// Circular Queue

void insertCQ(struct Queue *q, int x)
{
    if ((q->rear + 1) % q->size == q->front)
    {
        printf("Queue is Full\n");
        return;
    }

    if (q->front == -1)
        q->front = q->rear = 0;
    else
        q->rear = (q->rear + 1) % q->size;

    q->a[q->rear] = x;
}

void deleteCQ(struct Queue *q)
{
    if (q->front == -1)
    {
        printf("Queue is Empty\n");
        return;
    }

    printf("Deleted: %d\n", q->a[q->front]);

    if (q->front == q->rear)
        q->front = q->rear = -1;
    else
        q->front = (q->front + 1) % q->size;
}

void displayCQ(struct Queue *q)
{
    int i;

    if (q->front == -1)
    {
        printf("Queue is Empty\n");
        return;
    }

    printf("Circular Queue: ");

    i = q->front;

    while (1)
    {
        printf("%d ", q->a[i]);

        if (i == q->rear)
            break;

        i = (i + 1) % q->size;
    }

    printf("\n");
}

// Priority Queue

void insertPQ(struct Queue *q, int x, int priority)
{
    if (q->rear == q->size - 1)
    {
        printf("Priority Queue is Full\n");
        return;
    }

    q->rear++;
    q->a[q->rear] = x;
    q->p[q->rear] = priority;
}

void deletePQ(struct Queue *q)
{
    int i, pos;

    if (q->rear == -1)
    {
        printf("Priority Queue is Empty\n");
        return;
    }

    pos = 0;

    for (i = 1; i <= q->rear; i++)
    {
        if (q->p[i] < q->p[pos])
            pos = i;
    }

    printf("Deleted element: %d\n", q->a[pos]);

    for (i = pos; i < q->rear; i++)
    {
        q->a[i] = q->a[i + 1];
        q->p[i] = q->p[i + 1];
    }

    q->rear--;
}

void displayPQ(struct Queue *q)
{
    int i;

    if (q->rear == -1)
    {
        printf("Priority Queue is Empty\n");
        return;
    }

    printf("\nElement\tPriority\n");

    for (i = 0; i <= q->rear; i++)
        printf("%d\t%d\n", q->a[i], q->p[i]);
}

int main()
{
    struct Queue q;
    int choice, ch, x, priority;

    printf("Enter queue size: ");
    scanf("%d", &q.size);

    if (q.size <= 0 || q.size > MAX)
        return 0;

    q.a = (int *)malloc(q.size * sizeof(int));
    q.p = (int *)malloc(q.size * sizeof(int));

    if (q.a == NULL || q.p == NULL)
    {
        printf("Memory allocation failed\n");
        free(q.a);
        free(q.p);
        return 0;
    }

    do
    {
        printf("\n1. Circular Queue");
        printf("\n2. Priority Queue");
        printf("\n0. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            q.front = q.rear = -1;

            do
            {
                printf("\n1. Insert");
                printf("\n2. Delete");
                printf("\n3. Display");
                printf("\n0. Back");
                printf("\nEnter choice: ");
                scanf("%d", &ch);

                if (ch == 1)
                {
                    printf("Enter element: ");
                    scanf("%d", &x);
                    insertCQ(&q, x);
                }
                else if (ch == 2)
                    deleteCQ(&q);
                else if (ch == 3)
                    displayCQ(&q);

            } while (ch != 0);
        }

        else if (choice == 2)
        {
            q.rear = -1;

            do
            {
                printf("\n1. Insert");
                printf("\n2. Delete");
                printf("\n3. Display");
                printf("\n0. Back");
                printf("\nEnter choice: ");
                scanf("%d", &ch);

                if (ch == 1)
                {
                    printf("Enter element: ");
                    scanf("%d", &x);

                    printf("Enter priority: ");
                    scanf("%d", &priority);

                    insertPQ(&q, x, priority);
                }
                else if (ch == 2)
                    deletePQ(&q);
                else if (ch == 3)
                    displayPQ(&q);

            } while (ch != 0);
        }

    } while (choice != 0);

    free(q.a);
    free(q.p);

    return 0;
}
