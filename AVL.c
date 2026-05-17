#include <stdio.h>
#include <stdlib.h>
#undef max

struct node
{
    int data;
    struct node *left, *right;
    int height;
};

// Height
int getHeight(struct node* root)
{
    if(root == NULL)
        return 0;

    return root->height;
}

// Max
int max(int a, int   b)
{
    return (a > b) ? a : b;
}

// Create Node
struct node* createNode(int val)
{
    struct node* newNode = (struct node*) malloc(sizeof(struct node));

    newNode->data = val;
    newNode->left = NULL;
    newNode->right = NULL;
    newNode->height = 1;

    return newNode;
}

// Balance Factor
int getBalance(struct node* root)
{
    if(root == NULL)
        return 0;

    return getHeight(root->left) - getHeight(root->right);
}

// Right Rotate
struct node* rightRotate(struct node* y)
{
    struct node* x = y->left;
    struct node* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = 1 + max(getHeight(y->left), getHeight(y->right));
    x->height = 1 + max(getHeight(x->left), getHeight(x->right));

    return x;
}

// Left Rotate
struct node* leftRotate(struct node* x)
{
    struct node* y = x->right;
    struct node* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = 1 + max(getHeight(x->left), getHeight(x->right));
    y->height = 1 + max(getHeight(y->left), getHeight(y->right));

    return y;
}

// Insert
struct node* insert(struct node* root, int val)
{
    // BST Insert
    if(root == NULL)
        return createNode(val);

    if(val < root->data)
        root->left = insert(root->left, val);

    else if(val > root->data)
        root->right = insert(root->right, val);

    else
        return root;

    // Update height
    root->height = 1 + max(getHeight(root->left), getHeight(root->right));

    int bf = getBalance(root);

    // LL
    if(bf > 1 && val < root->left->data)
        return rightRotate(root);

    // RR
    if(bf < -1 && val > root->right->data)
        return leftRotate(root);

    // LR
    if(bf > 1 && val > root->left->data)
    {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RL
    if(bf < -1 && val < root->right->data)
    {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

// Search
void search(struct node* root, int key)
{
    if(root == NULL)
    {
        printf("Node not found\n");
        return;
    }

    if(key == root->data)
    {
        printf("Node found\n");
        return;
    }

    if(key < root->data)
        search(root->left, key);
    else
        search(root->right, key);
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

// Delete
struct node* deleteNode(struct node* root, int val)
{
    if(root == NULL)
        return NULL;

    // Search node
    if(val < root->data)
        root->left = deleteNode(root->left, val);

    else if(val > root->data)
        root->right = deleteNode(root->right, val);

    // Node found
    else
    {
        // Leaf node
        if(root->left == NULL && root->right == NULL)
        {
            free(root);
            return NULL;
        }

        // One child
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

        // Two children
        struct node* ipre = inorderPred(root);

        root->data = ipre->data;

        root->left = deleteNode(root->left, ipre->data);
    }

    // Update height
    root->height = 1 + max(getHeight(root->left), getHeight(root->right));

    int bf = getBalance(root);

    // LL
    if(bf > 1 && getBalance(root->left) >= 0)
        return rightRotate(root);

    // LR
    if(bf > 1 && getBalance(root->left) < 0)
    {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RR
    if(bf < -1 && getBalance(root->right) <= 0)
        return leftRotate(root);

    // RL
    if(bf < -1 && getBalance(root->right) > 0)
    {
        root->right = rightRotate(root->right);
        return leftRotate(root);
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

// Main
int main()
{
    struct node* root = NULL;

    root = insert(root, 30);
    root = insert(root, 20);
    root = insert(root, 40);
    root = insert(root, 10);
    root = insert(root, 25);

    printf("Inorder Traversal : ");
    inorder(root);

    printf("\n");

    search(root, 25);

    root = deleteNode(root, 20);

    printf("After Deletion : ");
    inorder(root);

    return 0;
}