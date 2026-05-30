#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>

#define MAX 100

int queue[MAX];
int front = -1, rear = -1;

// Color Function
void color(int c)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

// Loading Effect
void loading()
{
    int i;

    printf("\n\n\tLoading System ");

    for(i = 0; i < 6; i++)
    {
        printf(".");
        Sleep(300);
    }
}

// Border Design
void border()
{
    printf("\n");
    color(11);

    printf("\t====================================================\n");

    color(15);
}

// Header
void header()
{
    system("cls");

    color(11);
    border();

    color(14);
    printf("\t        DIGITAL QUEUE MANAGEMENT SYSTEM\n");

    color(11);
    border();

    color(10);
    printf("\n\t     Hospital & Government Office Queue\n\n");

    color(15);
}

// Generate Token
void enqueue(int token)
{
    FILE *fp;

    if(rear == MAX - 1)
    {
        color(12);
        printf("\n\tQueue is FULL !");
        return;
    }

    if(front == -1)
        front = 0;

    rear++;
    queue[rear] = token;

    // Store in file
    fp = fopen("queue.txt", "a");

    if(fp == NULL)
    {
        color(12);
        printf("\n\tFile Error !");
        return;
    }

    fprintf(fp, "%d\n", token);

    fclose(fp);

    color(10);

    border();

    printf("\t     TOKEN GENERATED SUCCESSFULLY\n");

    border();

    color(14);
    printf("\n\t         Your Token Number : %d\n", token);

    color(15);
}

// Serve Customer
void dequeue()
{
    if(front == -1 || front > rear)
    {
        color(12);
        printf("\n\tNo Customers In Queue !");
    }
    else
    {
        color(10);

        border();

        printf("\t        NOW SERVING TOKEN : %d\n", queue[front]);

        border();

        front++;
    }

    color(15);
}

// Display Queue
void display()
{
    int i;

    if(front == -1 || front > rear)
    {
        color(12);
        printf("\n\tQueue is Empty !");
    }
    else
    {
        color(11);

        border();

        color(14);
        printf("\t          CURRENT QUEUE STATUS\n");

        color(11);

        border();

        for(i = front; i <= rear; i++)
        {
            color(10);
            printf("\n\t\t>> Token %d", queue[i]);
        }

        printf("\n");

        color(11);

        border();
    }

    color(15);
}

// Next Customer
void peek()
{
    if(front == -1 || front > rear)
    {
        color(12);
        printf("\n\tNo Customers Waiting !");
    }
    else
    {
        color(14);

        border();

        printf("\t        NEXT CUSTOMER TOKEN : %d\n", queue[front]);

        border();
    }

    color(15);
}

// Display File Records
void displayFile()
{
    FILE *fp;
    int token;

    fp = fopen("queue.txt", "r");

    if(fp == NULL)
    {
        color(12);
        printf("\n\tNo Stored Data Found !");
        return;
    }

    color(11);

    border();

    color(14);
    printf("\t          STORED TOKEN RECORDS\n");

    color(11);

    border();

    while(fscanf(fp, "%d", &token) != EOF)
    {
        color(10);
        printf("\n\t\t>> Token %d", token);
    }

    printf("\n");

    color(11);

    border();

    fclose(fp);

    color(15);
}

// Main Function
int main()
{
    int choice;
    int token = 1;

    FILE *fp;

    // Clear old file
    fp = fopen("queue.txt", "w");
    fclose(fp);

    loading();

    while(1)
    {
        header();

        color(14);

        printf("\t 1. Generate Token\n");
        printf("\t 2. Serve Customer\n");
        printf("\t 3. Display Current Queue\n");
        printf("\t 4. Next Customer\n");
        printf("\t 5. Display Stored File Data\n");
        printf("\t 6. Exit\n");

        color(11);

        border();

        color(15);

        printf("\n\t Enter Your Choice : ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                enqueue(token);
                token++;
                break;

            case 2:
                dequeue();
                break;

            case 3:
                display();
                break;

            case 4:
                peek();
                break;

            case 5:
                displayFile();
                break;

            case 6:
                color(10);

                printf("\n\n\tThank You For Using The System !\n\n");

                exit(0);

            default:
                color(12);
                printf("\n\tInvalid Choice !");
        }

        color(15);

        printf("\n\n\tPress Any Key To Continue...");
        getch();
    }

    return 0;
}
