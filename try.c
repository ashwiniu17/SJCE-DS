#include <stdio.h>
#include <string.h>
#include <stdlib.h>
struct Student
{
    char name[50];
    int reg_no;
    float marks[3];
    float average_marks;
};
void readStudent(struct Student *s, int n)
{
    int i , j;
    for(i=0;i<n;i++)
    {
        printf("Enter Student details: %d\n",i+1);

        printf("Enter the name:\n");
        scanf(" %49[^\n]",(s+i)->name);
        
        printf("Enter the reg_no:\n");
        scanf("%d",&(s+i)->reg_no);

        for(j=0;j<3;j++)
        {
            printf("Enter marks in test %d : ",j+1);
            scanf("%f",&(s+i)->marks[j]);
        }
        (s+i)->average_marks=0;

    }
}
void calculateAverage(struct Student *s , int n)
{
    int i;
    float m1,m2,m3,sum;
    for(i=0;i<n;i++)
    {
        m1=(s+i)->marks[0];
        m2=(s+i)->marks[1];
        m3=(s+i)->marks[2];
        if(m1<=m2 && m1<=m3)
         sum=m2+m3;
        else if(m2<=m1 && m2<=m3)
         sum=m1+m3;
        else
         sum=m1+m2;
        (s+i)->average_marks=sum/2;

        printf("Student %d Average: %.2f\n", i+1, (s+i)->average_marks);
    }
    printf("Average calucated successfully:\n");
}
void display(struct Student *s, int n)
{
    int i;
    printf("---------------\n");
    printf("Name\t\tReg.no\tTest1\tTest2\tTest3\tAvergae marks\n");
    printf("\n----------------");

    for(i=0;i<n;i++)
    printf("%-15s %d\t %.2f\t %.2f\t %.2f\t %.2f\n",
    (s+i)->name,
    (s+i)->reg_no,
    (s+i)->marks[0],
    (s+i)->marks[1],
    (s+i)->marks[2],
    (s+i)->average_marks
    );
}
int main()
{
    struct Student *ptr;
    int n , choice;

    printf("ENter the number of stusnts:");
    scanf("%d", &n);

    ptr=(struct Student *)malloc(n * sizeof(struct Student));
    if(ptr == NULL)
    {
        printf("Memory allocation failed:\n");
        return 1;

    }
    do
    {
        printf("=======MENU========\n");
        printf("1.read\n");
        printf("2.display\n");
        printf("3.calculate\n");
        printf("4.exit\n");
        printf("\n=========");

        printf("Enter your choice:\n");
        if(scanf("%d",&choice)!=1)
        {
            printf("invalid:\n");
            break;
        }
        switch (choice)
        {
        case 1:
            readStudent(ptr, n);
            break;
        case 2:
            display(ptr,n);
            break;
        case 3:
            calculateAverage(ptr,n);
            break;
        case 4:
            printf("Exiting program........\n");
            break;
        default:
            printf("Invalid choice\n");
            break;
        }
    }while(choice != 4);
    
    free(ptr);
    
    return 0;
    
}