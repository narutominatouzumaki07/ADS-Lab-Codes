#include <stdio.h>
#include <string.h>

struct Job
{
    int jobNo;
    char jobName[20];
    int priority;
};

// Max Heap and Min Heap
struct Job maxHeap[100], minHeap[100];

int maxSize = 0;
int minSize = 0;

// Swap Function
void swap(struct Job *a, struct Job *b)
{
    struct Job temp = *a;
    *a = *b;
    *b = temp;
}

// Insert in Max Heap
void insertMax(struct Job j)
{
    maxHeap[maxSize] = j;

    int i = maxSize;

    maxSize++;

    while(i > 0 && maxHeap[i].priority > maxHeap[(i-1)/2].priority)
    {
        swap(&maxHeap[i], &maxHeap[(i-1)/2]);

        i = (i-1)/2;
    }
}

// Insert in Min Heap
void insertMin(struct Job j)
{
    minHeap[minSize] = j;

    int i = minSize;

    minSize++;

    while(i > 0 && minHeap[i].priority < minHeap[(i-1)/2].priority)
    {
        swap(&minHeap[i], &minHeap[(i-1)/2]);

        i = (i-1)/2;
    }
}

// Display Queue
void display()
{
    printf("\nJob Queue:\n");

    for(int i = 0; i < maxSize; i++)
    {
        printf("Job No: %d\n", maxHeap[i].jobNo);
        printf("Job Name: %s\n", maxHeap[i].jobName);
        printf("Priority: %d\n\n", maxHeap[i].priority);
    }
}

// Highest Priority Job
void highestPriority()
{
    printf("\nHighest Priority Job:\n");

    printf("Job No: %d\n", maxHeap[0].jobNo);
    printf("Job Name: %s\n", maxHeap[0].jobName);
    printf("Priority: %d\n", maxHeap[0].priority);
}

// Lowest Priority Job
void lowestPriority()
{
    printf("\nLowest Priority Job:\n");

    printf("Job No: %d\n", minHeap[0].jobNo);
    printf("Job Name: %s\n", minHeap[0].jobName);
    printf("Priority: %d\n", minHeap[0].priority);
}

// Main Function
int main()
{
    struct Job j1 = {1, "Print", 3};
    struct Job j2 = {2, "Scan", 1};
    struct Job j3 = {3, "Backup", 5};
    struct Job j4 = {4, "Update", 2};

    // Insert in both heaps
    insertMax(j1);
    insertMax(j2);
    insertMax(j3);
    insertMax(j4);

    insertMin(j1);
    insertMin(j2);
    insertMin(j3);
    insertMin(j4);

    display();

    highestPriority();

    lowestPriority();

    return 0;
}