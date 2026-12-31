#include <stdio.h>
#include <stdlib.h>

void display(int *a , int *n)
{
    int i;
    printf("Array: ");
    for(i=0; i < n ; i++)
    {
       printf("%d", a[i]);
    }
    printf("\n");
}

void insertPos(int *a , int *n , int pos , int value)
{
    int i;
    for( i=*n ; i>=pos ; i-- )
      a[i]=a[i-1];
    a[pos-1]=value;
    (*n)++;
}

void deleteKey(int *a , int *n)
{
    int i, key , pos=-1;
    if(*n==0)
    {
        printf("Array is empty\n");
        return 1;
    }
    printf("Enter the key to delete : ");
    scanf("%d", &key);
    

    for(i=0;i<*n;i++)
    {
        if(a[i]==key)
        {
            pos=i;
            break;
        }
    }
    if(pos==-1)
    {
        printf("Key not found\n");
        return;
    }
    for(i=pos;i<*n-1;i++)
      a[i]=a[i+1];
    (*n)--;
}

void searchPos(int *a , int n)
{
    int pos;
    printf("Enter the postion to search: ");
    scanf("%d", &pos);
    if(pos<1 || pos >n )
      printf("Invalid postion");
    else
    printf("Element = %d\n" , a[pos-1]);
}


void reverse(int *a, int n)
{
    int i , temp;
    for(i=0;i<n/2;i++)
    {
        temp=a[i];
        a[i]=a[n-1-i];
        a[n-1-i]=temp;

    }
}