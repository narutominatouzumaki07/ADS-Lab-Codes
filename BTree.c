#include <stdio.h>
#include <stdlib.h>

#define MAX 3

struct BTreeNode
{
    int val[MAX];
    int count;

    struct BTreeNode *child[MAX + 1];
};

struct BTreeNode *root = NULL;

// Create Node
struct BTreeNode* createNode(int val, struct BTreeNode* child)
{
    struct BTreeNode* new = (struct BTreeNode*) malloc(sizeof(struct BTreeNode));

    new->val[1] = val;
    new->count = 1;

    new->child[0] = root;
    new->child[1] = child;

    return new;
}

// Insert Value in Node
void insertValue(int val, int pos,
                 struct BTreeNode* node,
                 struct BTreeNode* child)
{
    int j = node->count;

    while(j > pos)
    {
        node->val[j+1] = node->val[j];
        node->child[j+1] = node->child[j];

        j--;
    }

    node->val[j+1] = val;
    node->child[j+1] = child;

    node->count++;
}

// Split Node
void splitNode(int val, int *pval, int pos,
               struct BTreeNode* node,
               struct BTreeNode* child,
               struct BTreeNode** newNode)
{
    int mid;

    if(pos > 1)
        mid = 2;
    else
        mid = 1;

    *newNode = (struct BTreeNode*) malloc(sizeof(struct BTreeNode));

    int j = mid + 1;

    while(j <= MAX)
    {
        (*newNode)->val[j-mid] = node->val[j];
        (*newNode)->child[j-mid] = node->child[j];

        j++;
    }

    (*newNode)->count = MAX - mid;

    node->count = mid;

    if(pos <= mid)
        insertValue(val, pos, node, child);

    else
        insertValue(val, pos-mid, *newNode, child);

    *pval = node->val[node->count];

    (*newNode)->child[0] = node->child[node->count];

    node->count--;
}

// Set Value
int setValue(int val, int *pval,
             struct BTreeNode* node,
             struct BTreeNode** child)
{
    int pos;

    if(node == NULL)
    {
        *pval = val;
        *child = NULL;

        return 1;
    }

    if(val < node->val[1])
    {
        pos = 0;
    }

    else
    {
        for(pos = node->count;
            (val < node->val[pos] && pos > 1);
            pos--);

        if(val == node->val[pos])
        {
            printf("Duplicates not allowed\n");
            return 0;
        }
    }

    if(setValue(val, pval, node->child[pos], child))
    {
        if(node->count < MAX)
        {
            insertValue(*pval, pos, node, *child);
        }

        else
        {
            splitNode(*pval, pval, pos,
                      node, *child, child);

            return 1;
        }
    }

    return 0;
}

// Insert Node
void insert(int val)
{
    int flag, i;

    struct BTreeNode *child;

    flag = setValue(val, &i, root, &child);

    if(flag)
    {
        root = createNode(i, child);
    }
}

// Inorder Traversal
void inorder(struct BTreeNode* node)
{
    if(node)
    {
        int i;

        for(i = 0; i < node->count; i++)
        {
            inorder(node->child[i]);

            printf("%d ", node->val[i+1]);
        }

        inorder(node->child[i]);
    }
}

// Main Function
int main()
{
    insert(10);
    insert(20);
    insert(5);
    insert(6);
    insert(12);
    insert(30);

    printf("Inorder Traversal : ");

    inorder(root);

    return 0;
}