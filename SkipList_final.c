#include <stdio.h>
#include <stdlib.h>

#define MAX 3

struct node
{
    int data;

    struct node* next[MAX];
};

struct node* head[MAX];

// Create Node
struct node* createNode(int val)
{
    struct node* new =
      (struct node*) malloc(sizeof(struct node));

    new->data = val;

    for(int i = 0; i < MAX; i++)
    {
        new->next[i] = NULL;
    }

    return new;
}

// Initialize Heads
void initialize()
{
    for(int i = 0; i < MAX; i++)
    {
        head[i] = NULL;
    }
}

// Insert
void insert(int val)
{
    struct node* new = createNode(val);

    // Simple level logic
    int level = val % MAX;

    for(int i = 0; i <= level; i++)
    {
        // Insert at beginning
        if(head[i] == NULL ||
           val < head[i]->data)
        {
            new->next[i] = head[i];

            head[i] = new;
        }

        else
        {
            struct node* temp = head[i];

            while(temp->next[i] != NULL &&
                  temp->next[i]->data < val)
            {
                temp = temp->next[i];
            }

            new->next[i] =
                temp->next[i];

            temp->next[i] = new;
        }
    }
}

// Display
void display()
{
    for(int i = MAX-1; i >= 0; i--)
    {
        printf("Level %d : ", i);

        struct node* temp = head[i];

        while(temp != NULL)
        {
            printf("%d ", temp->data);

            temp = temp->next[i];
        }

        printf("\n");
    }
}

// Search
void search(int key)
{
    struct node* temp = head[0];

    while(temp != NULL)
    {
        if(temp->data == key)
        {
            printf("Found\n");

            return;
        }

        temp = temp->next[0];
    }

    printf("Not Found\n");
}

// Main
int main()
{
    initialize();

    insert(10);

    insert(20);

    insert(15);

    insert(25);

    insert(30);

    display();

    search(20);

    search(100);

    return 0;
}