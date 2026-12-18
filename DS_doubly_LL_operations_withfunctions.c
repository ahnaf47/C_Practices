#include<stdio.h>
#include<stdlib.h>
#include<string.h>

struct student
{
    int roll;
    char name[50];
    float cgpa;
    struct student *next, *prev;
};

struct student *start = NULL;

void traverse()
{
    printf("Traverse Function Called\n");
    struct student *i = start;
    while(i->next->next != NULL)
    {
        i = i->next;
        if(i->next == NULL)
        {
            while(i != NULL)
            {
                 printf("Roll: %d Name: %s CGPA: %.1f", i->roll, i->name,i->cgpa);
                 i = i->prev;
            }
        }
    }
}

struct student *createnode()
{
    printf("CreateNode Function Called\n");
    int a;
    char b[50];
    float c;

    printf("Enter your Roll: ");
    scanf("%d",&a);
    printf("Enter your Name: ");
    scanf(" %49s",&b);
    printf("Enter your CGPA: ");
    scanf(" %f",&c);
    struct student *newnode;

    newnode = (struct student*)malloc(sizeof(struct student));

    newnode->roll = a;
    strcpy(newnode->name, b);
    newnode->cgpa = c;
    newnode->next = NULL;
    newnode->prev = NULL;

    return newnode;
}
void insert_last()
{
    printf("Insert_Last Function Called\n");
    struct student *newnode = createnode();

    if(start == NULL)
    {
        start = newnode;
    }
    else if(newnode->roll < start->roll)
    {
        newnode->next = start;
        start->prev- newnode;
        start = newnode;
    }
    else
    {
        struct student *i = start;
        while(i->next != NULL && i->next->roll
              < newnode->roll)
        {
            i = i->next;
        }
        newnode->prev = i;
        i->next = newnode;

        if(i->next != NULL)
        {
            i->next->prev = newnode;
        }

        i->next = newnode;
    }
}

void insert_first()
{
    printf("Insert_First Function Called\n");
    struct student *newnode = createnode();
    if(start == NULL)
    {
        start = newnode;
    }
    else
    {
        start->prev = newnode;
        newnode->next = start;
        start = newnode;

    }
}

void insert_any()
{
    printf("Insert_Any Function Called\n");
    struct student *newnode = createnode();

    int search;
    printf("After which you want to insert? ");
    scanf("%d",&search);

    if(start == NULL)
    {
        start = newnode;
    }
    else
    {
        struct student *i = start;
        while(i != NULL)
        {
            if(i->roll == search)
            {
                newnode->prev = i;
                newnode->next = i->next;
                i->next->prev = newnode;
                i->next = newnode;

            }
            i = i->next;
        }
    }
}
void delete_first()
{
    if(start == NULL)
    {
        printf("Underflow\n");
    }
    else
    {
        start = start->next;
        start->prev = NULL;
    }
}

void delete_last()
{
    if(start == NULL)
    {
        printf("Underflow\n");
    }
    else if(start->next == NULL)
    {
        start = NULL;
    }
    else
    {
        struct student *i = start;
        while(i->next->next != NULL)
        {
            i = i->next;
        }
        i->next = NULL;
    }
}

void delete_any()
{
     struct student *i = start;
    int search;
    printf("Which ID You want to delete? ");
    scanf("%d",&search);

    if(start == NULL)
    {
        printf("Underflow\n");
    }
    else if(start->roll == search)
    {
        start = start->next;
        start->prev = NULL;
    }
    else
    {

        while(i != NULL)
        {
            if(i->next->roll == search)
            {
                if(i->next->next == NULL)
                {
                    i->next = NULL;
                }
                else
                {
                    i->next->next->prev = i;
                    i->next = i->next->next;

                    break;
                }

            }
            i = i->next;
        }
    }
}
int main()
{
    insert_last();
    insert_last();
    insert_last();
    traverse();

    return 0;
}
