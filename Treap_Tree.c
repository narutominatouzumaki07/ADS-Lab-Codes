#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int key;
    int priority;

    struct Node *left, *right;
};

// Create Node
struct Node* createNode(int key, int priority)
{
    struct Node* new =
      (struct Node*) malloc(sizeof(struct Node));

    new->key = key;

    new->priority = priority;

    new->left = NULL;
    new->right = NULL;

    return new;
}

// Right Rotation
struct Node* rightRotate(struct Node* y)
{
    struct Node* x = y->left;

    y->left = x->right;

    x->right = y;

    return x;
}

// Left Rotation
struct Node* leftRotate(struct Node* x)
{
    struct Node* y = x->right;

    x->right = y->left;

    y->left = x;

    return y;
}

// Insert
struct Node* insert(struct Node* root,
                    int key,
                    int priority)
{
    // BST insertion
    if(root == NULL)
    {
        return createNode(key, priority);
    }

    // Left subtree
    if(key < root->key)
    {
        root->left =
          insert(root->left, key, priority);

        // Heap violation
        if(root->left->priority >
           root->priority)
        {
            root = rightRotate(root);
        }
    }

    // Right subtree
    else if(key > root->key)
    {
        root->right =
          insert(root->right, key, priority);

        // Heap violation
        if(root->right->priority >
           root->priority)
        {
            root = leftRotate(root);
        }
    }

    return root;
}

// Delete Node
struct Node* deleteNode(struct Node* root,
                        int key)
{
    if(root == NULL)
    {
        return NULL;
    }

    // Search left
    if(key < root->key)
    {
        root->left =
          deleteNode(root->left, key);
    }

    // Search right
    else if(key > root->key)
    {
        root->right =
          deleteNode(root->right, key);
    }

    // Node found
    else
    {
        // Leaf node
        if(root->left == NULL &&
           root->right == NULL)
        {
            free(root);

            return NULL;
        }

        // Rotate right
        else if(root->left != NULL &&
           (root->right == NULL ||
            root->left->priority >
            root->right->priority))
        {
            root = rightRotate(root);

            root->right =
              deleteNode(root->right, key);
        }

        // Rotate left
        else
        {
            root = leftRotate(root);

            root->left =
              deleteNode(root->left, key);
        }
    }

    return root;
}

// Search
void search(struct Node* root, int key)
{
    if(root == NULL)
    {
        printf("Key not found\n");

        return;
    }

    if(key == root->key)
    {
        printf("Key found\n");

        return;
    }

    if(key < root->key)
    {
        search(root->left, key);
    }

    else
    {
        search(root->right, key);
    }
}

// Inorder Traversal
void inorder(struct Node* root)
{
    if(root != NULL)
    {
        inorder(root->left);

        printf("(%d,%d) ",
          root->key,
          root->priority);

        inorder(root->right);
    }
}

// Main Function
int main()
{
    struct Node* root = NULL;

    root = insert(root, 50, 80);

    root = insert(root, 30, 100);

    root = insert(root, 70, 60);

    root = insert(root, 20, 90);

    printf("Inorder Traversal:\n");

    inorder(root);

    printf("\n");

    search(root, 70);

    root = deleteNode(root, 30);

    printf("\nAfter Deletion:\n");

    inorder(root);

    return 0;
}