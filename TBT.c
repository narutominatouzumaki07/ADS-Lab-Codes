#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *left, *right;
    int lthread, rthread;
};

// Create Node
struct node* createNode(int val)
{
    struct node* new = (struct node*) malloc(sizeof(struct node));

    new->data = val;
    new->left = NULL;
    new->right = NULL;

    // 1 means thread
    new->lthread = 1;
    new->rthread = 1;

    return new;
}

// Insert in Threaded Binary Tree
struct node* insert(struct node* root, int val)
{
    struct node *ptr = root, *parent = NULL;

    while(ptr != NULL)
    {
        parent = ptr;

        if(val < ptr->data)
        {
            if(ptr->lthread == 0)
                ptr = ptr->left;
            else
                break;
        }

        else if(val > ptr->data)
        {
            if(ptr->rthread == 0)
                ptr = ptr->right;
            else
                break;
        }

        else
        {
            printf("No duplicates\n");
            return root;
        }
    }

    struct node* new = createNode(val);

    // First node
    if(parent == NULL)
    {
        root = new;
        return root;
    }

    // Left insert
    if(val < parent->data)
    {
        new->left = parent->left;
        new->right = parent;

        parent->lthread = 0;
        parent->left = new;
    }

    // Right insert
    else
    {
        new->right = parent->right;
        new->left = parent;

        parent->rthread = 0;
        parent->right = new;
    }

    return root;
}

// Inorder Successor
struct node* inorderSuccessor(struct node* ptr)
{
    // If thread exists
    if(ptr->rthread == 1)
    {
        return ptr->right;
    }

    // Go to right subtree
    ptr = ptr->right;

    // Find leftmost node
    while(ptr->lthread == 0)
    {
        ptr = ptr->left;
    }

    return ptr;
}

// Inorder Traversal
void inorder(struct node* root)
{
    if(root == NULL)
    {
        return;
    }

    struct node* ptr = root;

    // Go to leftmost node
    while(ptr->lthread == 0)
    {
        ptr = ptr->left;
    }

    while(ptr != NULL)
    {
        printf("%d ", ptr->data);

        ptr = inorderSuccessor(ptr);
    }
}

// Main Function
int main()
{
    struct node* root = NULL;

    root = insert(root, 20);
    root = insert(root, 10);
    root = insert(root, 30);
    root = insert(root, 5);
    root = insert(root, 15);

    printf("Inorder Traversal : ");
    inorder(root);

    return 0;
}