#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node* left;
    struct node* right;
};

// Create Node
struct node* createNode(int val)
{
    struct node* new = (struct node*) malloc(sizeof(struct node));

    new->data = val;
    new->left = NULL;
    new->right = NULL;

    return new;
}

// Insert in BST
struct node* insert(struct node* root, int val)
{
    if(root == NULL)
    {
        return createNode(val);
    }

    if(val < root->data)
    {
        root->left = insert(root->left, val);
    }
    else if(val > root->data)
    {
        root->right = insert(root->right, val);
    }

    return root;
}

// Inorder Predecessor
struct node* inorderPred(struct node* root)
{
    root = root->left;

    while(root->right != NULL)
    {
        root = root->right;
    }

    return root;
}

// Delete Node
struct node* deleteNode(struct node* root, int val)
{
    if(root == NULL)
    {
        return NULL;
    }

    // Search node
    if(val < root->data)
    {
        root->left = deleteNode(root->left, val);
    }
    else if(val > root->data)
    {
        root->right = deleteNode(root->right, val);
    }

    // Node found
    else
    {
        // CASE 1 : Leaf Node
        if(root->left == NULL && root->right == NULL)
        {
            free(root);
            return NULL;
        }

        // CASE 2 : One Child
        if(root->left == NULL)
        {
            struct node* temp = root->right;
            free(root);
            return temp;
        }

        if(root->right == NULL)
        {
            struct node* temp = root->left;
            free(root);
            return temp;
        }

        // CASE 3 : Two Children
        struct node* ipre = inorderPred(root);

        root->data = ipre->data;

        root->left = deleteNode(root->left, ipre->data);
    }

    return root;
}

// Inorder Traversal
void inorder(struct node* root)
{
    if(root != NULL)
    {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

// Preorder Traversal
void preorder(struct node* root)
{
    if(root != NULL)
    {
        printf("%d ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

// Postorder Traversal
void postorder(struct node* root)
{
    if(root != NULL)
    {
        postorder(root->left);
        postorder(root->right);
        printf("%d ", root->data);
    }
}

// Main Function
int main()
{
    struct node* root = NULL;

    root = insert(root, 50);
    root = insert(root, 30);
    root = insert(root, 70);
    root = insert(root, 20);
    root = insert(root, 40);
    root = insert(root, 60);
    root = insert(root, 80);

    printf("Inorder Traversal : ");
    inorder(root);

    printf("\nPreorder Traversal : ");
    preorder(root);

    printf("\nPostorder Traversal : ");
    postorder(root);

    int val;

    printf("\n\nEnter node to delete : ");
    scanf("%d", &val);

    root = deleteNode(root, val);

    printf("\nAfter Deletion\n");

    printf("Inorder Traversal : ");
    inorder(root);

    printf("\nPreorder Traversal : ");
    preorder(root);

    printf("\nPostorder Traversal : ");
    postorder(root);

    return 0;
}