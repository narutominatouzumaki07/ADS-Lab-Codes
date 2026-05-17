#include <stdio.h>
#include <stdlib.h>

#define RED 1
#define BLACK 0

struct node
{
    int data;
    int color;

    struct node *left, *right, *parent;
};

// Global pointer to inserted node
struct node* insertedNode = NULL;

// Create Node
struct node* createNode(int val)
{
    struct node* new =
      (struct node*) malloc(sizeof(struct node));

    new->data = val;

    new->color = RED;

    new->left = NULL;
    new->right = NULL;
    new->parent = NULL;

    return new;
}

// Left Rotate
struct node* leftRotate(struct node* root,
                        struct node* x)
{
    struct node* y = x->right;

    x->right = y->left;

    if(y->left != NULL)
    {
        y->left->parent = x;
    }

    y->parent = x->parent;

    if(x->parent == NULL)
    {
        root = y;
    }

    else if(x == x->parent->left)
    {
        x->parent->left = y;
    }

    else
    {
        x->parent->right = y;
    }

    y->left = x;

    x->parent = y;

    return root;
}

// Right Rotate
struct node* rightRotate(struct node* root,
                         struct node* y)
{
    struct node* x = y->left;

    y->left = x->right;

    if(x->right != NULL)
    {
        x->right->parent = y;
    }

    x->parent = y->parent;

    if(y->parent == NULL)
    {
        root = x;
    }

    else if(y == y->parent->left)
    {
        y->parent->left = x;
    }

    else
    {
        y->parent->right = x;
    }

    x->right = y;

    y->parent = x;

    return root;
}

// Recursive BST Insert
struct node* insert(struct node* root, int val)
{
    // Create node
    if(root == NULL)
    {
        insertedNode = createNode(val);

        return insertedNode;
    }

    // LEFT subtree
    if(val < root->data)
    {
        struct node* temp =
            insert(root->left, val);

        root->left = temp;

        temp->parent = root;
    }

    // RIGHT subtree
    else if(val > root->data)
    {
        struct node* temp =
            insert(root->right, val);

        root->right = temp;

        temp->parent = root;
    }

    else
    {
        printf("No duplicates\n");
    }

    return root;
}

// Fix Red Black Tree
struct node* fixInsert(struct node* root,
                       struct node* new)
{
    while(new != root &&
          new->parent->color == RED)
    {
        struct node* parent = new->parent;

        struct node* gp = parent->parent;

        // Parent is LEFT child
        if(parent == gp->left)
        {
            struct node* uncle = gp->right;

            // RED Uncle
            if(uncle != NULL &&
               uncle->color == RED)
            {
                parent->color = BLACK;

                uncle->color = BLACK;

                gp->color = RED;

                new = gp;
            }

            else
            {
                // LR Case
                if(new == parent->right)
                {
                    root =
                      leftRotate(root, parent);

                    new = parent;

                    parent = new->parent;
                }

                // LL Case
                root =
                  rightRotate(root, gp);

                parent->color = BLACK;

                gp->color = RED;
            }
        }

        // Parent is RIGHT child
        else
        {
            struct node* uncle = gp->left;

            // RED Uncle
            if(uncle != NULL &&
               uncle->color == RED)
            {
                parent->color = BLACK;

                uncle->color = BLACK;

                gp->color = RED;

                new = gp;
            }

            else
            {
                // RL Case
                if(new == parent->left)
                {
                    root =
                      rightRotate(root, parent);

                    new = parent;

                    parent = new->parent;
                }

                // RR Case
                root =
                  leftRotate(root, gp);

                parent->color = BLACK;

                gp->color = RED;
            }
        }
    }

    root->color = BLACK;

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

// Main Function
int main()
{
    struct node* root = NULL;

    root = insert(root, 10);
    root = fixInsert(root, insertedNode);

    root = insert(root, 20);
    root = fixInsert(root, insertedNode);

    root = insert(root, 30);
    root = fixInsert(root, insertedNode);

    root = insert(root, 15);
    root = fixInsert(root, insertedNode);

    root = insert(root, 5);
    root = fixInsert(root, insertedNode);

    printf("Inorder Traversal:\n");

    inorder(root);

    return 0;
}