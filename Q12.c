
#include <stdio.h>
#include <stdlib.h>

struct Queue
{
    int *a;
    int front, rear, size;
};

// Circular Queue operations

void insertCQ(struct Queue *q, int x)
{
    if ((q->rear + 1) % q->size == q->front)
    {
        printf("Circular Queue is Full\n");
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
        printf("Circular Queue is Empty\n");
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

// Double Ended Queue operations

void insertFront(struct Queue *q, int x)
{
    if ((q->rear + 1) % q->size == q->front)
    {
        printf("Deque is Full\n");
        return;
    }

    if (q->front == -1)
        q->front = q->rear = 0;
    else
        q->front = (q->front - 1 + q->size) % q->size;

    q->a[q->front] = x;
}

void insertRear(struct Queue *q, int x)
{
    if ((q->rear + 1) % q->size == q->front)
    {
        printf("Deque is Full\n");
        return;
    }

    if (q->front == -1)
        q->front = q->rear = 0;
    else
        q->rear = (q->rear + 1) % q->size;

    q->a[q->rear] = x;
}

void deleteFront(struct Queue *q)
{
    if (q->front == -1)
    {
        printf("Deque is Empty\n");
        return;
    }

    printf("Deleted: %d\n", q->a[q->front]);

    if (q->front == q->rear)
        q->front = q->rear = -1;
    else
        q->front = (q->front + 1) % q->size;
}

void deleteRear(struct Queue *q)
{
    if (q->front == -1)
    {
        printf("Deque is Empty\n");
        return;
    }

    printf("Deleted: %d\n", q->a[q->rear]);

    if (q->front == q->rear)
        q->front = q->rear = -1;
    else
        q->rear = (q->rear - 1 + q->size) % q->size;
}

void displayDeque(struct Queue *q)
{
    int i;

    if (q->front == -1)
    {
        printf("Deque is Empty\n");
        return;
    }

    printf("Deque: ");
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

int main()
{
    struct Queue q;
    int choice, ch, x;

    printf("Enter size of Queue: ");
    scanf("%d", &q.size);

    if (q.size <= 0)
        return 0;

    q.a = (int *)malloc(q.size * sizeof(int));

    if (q.a == NULL)
    {
        printf("Memory allocation failed\n");
        return 0;
    }

    q.front = q.rear = -1;

    do
    {
        printf("\n1. Circular Queue");
        printf("\n2. Double Ended Queue");
        printf("\n0. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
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

            q.front = q.rear = -1;
        }

        else if (choice == 2)
        {
            do
            {
                printf("\n1. Insert Front");
                printf("\n2. Insert Rear");
                printf("\n3. Delete Front");
                printf("\n4. Delete Rear");
                printf("\n5. Display");
                printf("\n0. Back");
                printf("\nEnter choice: ");
                scanf("%d", &ch);

                if (ch == 1)
                {
                    printf("Enter element: ");
                    scanf("%d", &x);
                    insertFront(&q, x);
                }
                else if (ch == 2)
                {
                    printf("Enter element: ");
                    scanf("%d", &x);
                    insertRear(&q, x);
                }
                else if (ch == 3)
                    deleteFront(&q);
                else if (ch == 4)
                    deleteRear(&q);
                else if (ch == 5)
                    displayDeque(&q);

            } while (ch != 0);

            q.front = q.rear = -1;
        }

    } while (choice != 0);

    free(q.a);

    return 0;
}
