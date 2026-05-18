#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    int data;
    struct node *left, *right;
    int lthread, rthread;
} node;

node *root = NULL;
node *head = NULL;

node* createNode(int value) {
    node *newNode = (node*)malloc(sizeof(node));

    newNode->data = value;
    newNode->lthread = 1;
    newNode->rthread = 1;

    return newNode;
}

void initialize() {
    head = (node*)malloc(sizeof(node));

    head->left = head;
    head->right = head;

    head->lthread = 0;
    head->rthread = 1;
}

node* inorderSuccessor(node *ptr) {
    if (ptr->rthread == 1)
        return ptr->right;

    ptr = ptr->right;

    while (ptr->lthread == 0)
        ptr = ptr->left;

    return ptr;
}

void insert(int value) {
    node *newNode = createNode(value);

    if (root == NULL) {
        root = newNode;

        newNode->left = head;
        newNode->right = head;

        head->left = root;

        printf("Inserted successfully.\n");
        return;
    }

    node *queue[100];
    int front = 0, rear = 0;

    queue[rear++] = root;

    while (front < rear) {
        node *current = queue[front++];

        if (current->lthread == 1) {
            newNode->left = current->left;
            newNode->right = current;

            current->left = newNode;
            current->lthread = 0;

            printf("Inserted successfully.\n");
            return;
        }
        else {
            queue[rear++] = current->left;
        }

        if (current->rthread == 1) {
            newNode->right = current->right;
            newNode->left = current;

            current->right = newNode;
            current->rthread = 0;

            printf("Inserted successfully.\n");
            return;
        }
        else {
            queue[rear++] = current->right;
        }
    }
}

void display() {
    if (root == NULL) {
        printf("Tree is empty.\n");
        return;
    }

    node *current = root;

    while (current->lthread == 0)
        current = current->left;

    printf("Inorder Traversal: ");

    while (current != head) {
        printf("%d ", current->data);
        current = inorderSuccessor(current);
    }

    printf("\n");
}

int main() {
    int choice, value;

    initialize();

    while (1) {
        printf("\n--- Threaded Binary Tree ---\n");

        printf("1. Insert\n");
        printf("2. Display (Inorder)\n");
        printf("3. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                printf("Enter value: ");
                scanf("%d", &value);

                insert(value);
                display();

                break;

            case 2:
                display();
                break;

            case 3:
                exit(0);

            default:
                printf("Invalid choice.\n");
        }
    }
}