
#include <stdio.h>

int a[20][20], visited[20], n, q[20];
int front = 0, rear = -1;

void DFS(int v)
{
    int i;
    printf("%d ", v);
    visited[v] = 1;

    for(i = 0; i < n; i++)
    {
        if(a[v][i] == 1 && visited[i] == 0)
            DFS(i);
    }
}

void BFS(int v)
{
    int i;
    for(i = 0; i < n; i++)
        visited[i] = 0;

    front = 0;
    rear = -1;

    q[++rear] = v;
    visited[v] = 1;

    while(front <= rear)
    {
        v = q[front++];
        printf("%d ", v);

        for(i = 0; i < n; i++)
        {
            if(a[v][i] == 1 && visited[i] == 0)
            {
                q[++rear] = i;
                visited[i] = 1;
            }
        }
    }
}

int main()
{
    int i, j, ch, v;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix:\n");
    for(i = 0; i < n; i++)
        for(j = 0; j < n; j++)
            scanf("%d", &a[i][j]);

    while(1)
    {
        printf("\n1.DFS 2.BFS 3.Exit");
        printf("\nEnter choice: ");
        scanf("%d", &ch);

        switch(ch)
        {
            case 1:
                for(i = 0; i < n; i++)
                    visited[i] = 0;

                printf("Enter starting vertex: ");
                scanf("%d", &v);

                DFS(v);
                break;

            case 2:
                printf("Enter starting vertex: ");
                scanf("%d", &v);

                BFS(v);
                break;

            case 3:
                return 0;

            default:
                printf("Invalid choice");
        }
    }
}
