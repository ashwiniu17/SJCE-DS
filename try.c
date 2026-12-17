#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Student
{
    char name[50];
    int reg_no;
    float marks[3];
    float average;
} ;
void readStudent( struct Student * s , int n)
{
    int i , j;
    for(i=0 ; i<n ;i++)
    {
        printf("\n Enter details of students %d \n", i+1);
        printf("\nEnter name:\n");
        scanf("%[^\n]",(s+i)->name);

        printf("\n Enter reg_no:\n");
        scanf("%d" , &(s+i)->reg_no);

        for ( j=0 ;j<3;j++)
        {
            printf("Enter marks in Test",j+1);
            scanf("%f",&(s+i)->marks[j]);
        }
        (s+i)->average=0
    }
}