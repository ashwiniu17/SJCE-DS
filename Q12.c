
#include <stdio.h>
#include <stdlib.h>

struct Queue
{
    int *a, front, rear, size;
};

// Circular Queue and Deque full condition
int isFull(struct Queue *q)
{
    return (q->rear + 1) % q->size == q->front;
}

// Circular Queue insertion
void insertCQ(struct Queue *q, int x)
{
    if (isFull(q))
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

// Circular Queue deletion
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

// Display Circular Queue
void display(struct Queue *q)
{
    int i;

    if (q->front == -1)
    {
        printf("Queue is Empty\n");
        return;
    }

    i = q->front;

    do
    {
        printf("%d ", q->a[i]);
        if (i == q->rear)
            break;
        i = (i + 1) % q->size;
    } while (1);

    printf("\n");
}

// Insert at Front
void insertFront(struct Queue *q, int x)
{
    if (isFull(q))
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

// Insert at Rear
void insertRear(struct Queue *q, int x)
{
    insertCQ(q, x);
}

// Delete from Front
void deleteFront(struct Queue *q)
{
    deleteCQ(q);
}

// Delete from Rear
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

int main()
{
    struct Queue q;
    int choice, ch, x;

    printf("Enter Queue Size: ");
    scanf("%d", &q.size);

    if (q.size < 2)
        return 0;

    q.a = (int *)malloc(q.size * sizeof(int));

    if (q.a == NULL)
        return 0;

    q.front = q.rear = -1;

    do
    {
        printf("\n1. Circular Queue");
        printf("\n2. Double Ended Queue");
        printf("\n0. Exit");
        printf("\nEnter Choice: ");
        scanf("%d", &choice);

        if (choice == 1 || choice == 2)
        {
            do
            {
                if (choice == 1)
                {
                    printf("\n1.Insert  2.Delete  3.Display");
                    printf("\n0.Back\n");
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
                        display(&q);
                }
                else
                {
                    printf("\n1.Insert Front  2.Insert Rear");
                    printf("\n3.Delete Front  4.Delete Rear");
                    printf("\n5.Display  0.Back\n");
                    scanf("%d", &ch);

                    if (ch == 1 || ch == 2)
                    {
                        printf("Enter element: ");
                        scanf("%d", &x);

                        if (ch == 1)
                            insertFront(&q, x);
                        else
                            insertRear(&q, x);
                    }
                    else if (ch == 3)
                        deleteFront(&q);
                    else if (ch == 4)
                        deleteRear(&q);
                    else if (ch == 5)
                        display(&q);
                }

            } while (ch != 0);

            q.front = q.rear = -1;
        }

    } while (choice != 0);

    free(q.a);
    return 0;
}
