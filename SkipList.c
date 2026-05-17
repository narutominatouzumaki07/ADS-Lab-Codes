#include <stdio.h>
#include <stdlib.h>

#define MAX 3

struct node
{
    int data;
    struct node* next[MAX];
};

// Create Node
struct node* createNode(int val)
{
    struct node* new = (struct node*) malloc(sizeof(struct node));

    new->data = val;

    for(int i = 0; i < MAX; i++)
    {
        new->next[i] = NULL;
    }

    return new;
}

struct node* head = NULL;

// Insert Node
void insert(int val, int level)
{
    struct node* new = createNode(val);

    for(int i = 0; i <= level; i++)
    {
        if(head == NULL || val < head->data)
        {
            new->next[i] = head;
            head = new;
        }

        else
        {
            struct node* temp = head;

            while(temp->next[i] != NULL &&
                  temp->next[i]->data < val)
            {
                temp = temp->next[i];
            }

            new->next[i] = temp->next[i];
            temp->next[i] = new;
        }
    }
}

// Display Skip List
void display()
{
    for(int i = MAX-1; i >= 0; i--)
    {
        struct node* temp = head;

        printf("Level %d : ", i);

        while(temp != NULL)
        {
            printf("%d ", temp->data);

            temp = temp->next[i];
        }

        printf("\n");
    }
}

// Search Node
void search(int key)
{
    struct node* temp = head;

    while(temp != NULL)
    {
        if(temp->data == key)
        {
            printf("Node found\n");
            return;
        }

        temp = temp->next[0];
    }

    printf("Node not found\n");
}

// Main Function
int main()
{
    insert(10, 2);
    insert(20, 1);
    insert(15, 0);
    insert(25, 2);

    display();

    search(20);

    return 0;
}