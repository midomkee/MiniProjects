#include <stdio.h>
#include <stdlib.h>
struct employee
{
    int id;
    char name[10];
    char email[20];
    int pswd;
    float salary;
}typedef employee;
void Add_all_employees(employee* arr,int size);
void Display_all_employees(employee* arr,int size);
void Display_employee(employee* arr,int size);
void Edit(employee* arr,int size);
int main()
{
    int choice;
    int size;
    printf("Enter array size: ");
    scanf("%i",&size);
    employee arr[size];
    do
    {
        printf("1-Add all employees\n");
        printf("2-Display all employees\n");
        printf("3-Display employee\n");
        printf("4-Edit employees\n");
        printf("5-Exit\n\n\n");
        printf("Enter your choice: ");
        scanf("%i",&choice);
        printf("Your choice is %i\n\n",choice);
        switch(choice)
        {
        case 1:
            printf("Add all employees\n");
            Add_all_employees(arr,size);
            printf("===================================\n");
            break;
        case 2:
            printf("Display all employees\n");
            Display_all_employees(arr,size);
            printf("===================================\n");
            break;
        case 3:
            printf("Display employee\n");
            Display_employee(arr,size);
            printf("===================================\n");
            break;
        case 4:
            printf("Edit\n");
            Edit(arr,size);
            printf("===================================\n");
            break;
        case 5:
            printf("Exit\n");
            printf("===================================\n");
            break;
        default:
            printf("invalid option\n");
            printf("===================================\n");
            break;
        }
    }while (choice!=5);
    return 0;
}
void Add_all_employees(employee* arr,int size)
{
    for (int i=0;i<size;i++)
    {
        printf("Enter id %i: ",i+1);
        scanf("%i",&arr[i].id);
        printf("Enter name %i: ",i+1);
        scanf("%s",arr[i].name);
        printf("Enter email %i: ",i+1);
        scanf("%s",arr[i].email);
        printf("Enter password %i: ",i+1);
        scanf("%i",&arr[i].pswd);
        printf("Enter the salary %i: ",i+1);
        scanf("%f",&arr[i].salary);
    }
}
void Display_all_employees(employee* arr,int size)
{
    for (int i=0;i<size;i++)
    {
        printf("Id %i= %i\n",i+1,arr[i].id);
        printf("Name %i= %s\n",i+1,arr[i].name);
        printf("Email %i= %s\n",i+1,arr[i].email);
        printf("password %i= %i\n",i+1,arr[i].pswd);
        printf("Salary %i= %f\n",i+1,arr[i].salary);
    }
}
void Display_employee(employee* arr,int size)
{
        int i;
        printf("Enter the index of the employee: ");
        scanf("%i",&i);
        printf("Id %i= %i\n",i,arr[i-1].id);
        printf("Name %i= %s\n",i,arr[i-1].name);
        printf("Email %i= %s\n",i,arr[i-1].email);
        printf("password %i= %i\n",i,arr[i-1].pswd);
        printf("Salary %i= %f\n",i,arr[i-1].salary);
}
void Edit(employee* arr,int size)
{
    int index;
    printf("enter the num of index which you want to edit: ");
    scanf("%i",&index);
    if(0<index && index<=size)
    {
        printf("Id %i= %i\n",index,arr[index-1].id);
        printf("Name %i= %s\n",index,arr[index-1].name);
        printf("Email %i= %s\n",index,arr[index-1].email);
        printf("password %i= %i\n",index,arr[index-1].pswd);
        printf("Salary %i= %f\n",index,arr[index-1].salary);
        printf("Enter new id %i: ",index);
        scanf("%i",&arr[index-1].id);
        printf("Enter new name %i: ",index);
        scanf("%s",&arr[index-1].name);
        printf("Enter new email %i: ",index);
        scanf("%s",&arr[index-1].email);
        printf("Enter new password %i: ",index);
        scanf("%i",&arr[index-1].pswd);
        printf("Enter new the salary %i: ",index);
        scanf("%f",&arr[index-1].salary);
        printf("succes\n");
    }
    else
        printf("invalid option\n");
}
