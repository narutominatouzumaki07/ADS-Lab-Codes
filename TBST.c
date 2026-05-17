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
    struct node* new =
      (struct node*) malloc(sizeof(struct node));

    new->data = val;

    new->left = NULL;
    new->right = NULL;

    // 1 means thread
    new->lthread = 1;
    new->rthread = 1;

    return new;
}

// Recursive Insert
struct node* insert(struct node* root,
                    int val)
{
    // First node
    if(root == NULL)
    {
        return createNode(val);
    }

    // LEFT side
    if(val < root->data)
    {
        // Real left child exists
        if(root->lthread == 0)
        {
            root->left =
              insert(root->left, val);
        }

        // Left thread exists
        else
        {
            struct node* new =
               createNode(val);

            // predecessor
            new->left = root->left;

            // successor
            new->right = root;

            root->left = new;

            root->lthread = 0;
        }
    }

    // RIGHT side
    else if(val > root->data)
    {
        // Real right child exists
        if(root->rthread == 0)
        {
            root->right =
              insert(root->right, val);
        }

        // Right thread exists
        else
        {
            struct node* new =
              createNode(val);

            // successor
            new->right = root->right;

            // predecessor
            new->left = root;

            root->right = new;

            root->rthread = 0;
        }
    }

    else
    {
        printf("No duplicates\n");
    }

    return root;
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

        // If right is thread
        if(ptr->rthread == 1)
        {
            ptr = ptr->right;
        }

        // Real right subtree exists
        else
        {
            ptr = ptr->right;

            while(ptr->lthread == 0)
            {
                ptr = ptr->left;
            }
        }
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

        printf("Inorder Traversal:\n");

        inorder(root);

        return 0;
    }