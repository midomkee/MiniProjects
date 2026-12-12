#include <stdio.h>
#include <stdlib.h>
void add_grades(int* arr,int size);
void display_grades(int* arr,int size);
void Edit(int* arr,int size);
int main()
{
    int choice;
    int size;
    printf("Enter array size: ");
    scanf("%i",&size);
    int arr[size];
    do
    {
       printf("1-Add all grades\n");
       printf("2-Add grade\n");
       printf("3-Display all grades\n");
       printf("4-Display grade\n");
       printf("5-Edit grade\n");
       printf("6-Delete grade\n");
       printf("7-Exit\n\n\n");
       printf("Enter your choice: ");
       scanf("%i",&choice);
       printf("Your choice is %i\n\n",choice);
       switch(choice)
       {
       case 1:
           printf("Add all grades\n");
           add_grades(arr,size);
           printf("===================================\n");
           break;
       case 2:
           printf("Add grade\n");
           printf("===================================\n");
           break;
       case 3:
           printf("Display all grades\n");
           display_grades(arr,size);
           printf("===================================\n");
           break;
       case 4:
           printf("Display grade\n");
           printf("===================================\n");
           break;
       case 5:
           printf("Edit grade\n");
           Edit(arr,size);
           printf("===================================\n");
           break;
       case 6:
           printf("Delete grade\n");
           printf("===================================\n");
           break;
       case 7:
           printf("Exit\n");
           printf("===================================\n");
           break;
       default:
           printf("invalid option\n");
           printf("===================================\n");
           break;
       }

    }while (choice!=7);
    return 0;
}
void add_grades(int* arr,int size)
{
    for (int i=0;i<size;i++)
    {
        printf("Enter grade %i: ",i+1);
        scanf("%i",&arr[i]);
    }
}
void display_grades(int* arr,int size)
{
    for (int i=0;i<size;i++)
    {
        printf("Grade %i= %i\n",i+1,arr[i]);
    }
}
void Edit(int* arr,int size)
{
    int index;
    printf("enter the num of index which you want to edit: ");
    scanf("%i",&index);
    if(0<index && index<=size)
    {
        printf("the num is %i\n",arr[index-1]);
        printf("Enter new num: ");
        scanf("%i",&arr[index-1]);
        printf("succes\n");
    }
    else
        printf("invalid option\n");
}
