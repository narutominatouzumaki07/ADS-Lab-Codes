#include <stdio.h>

int tree[100];

// Build Segment Tree
void build(int arr[], int node, int start, int end)
{
    // Leaf node
    if(start == end)
    {
        tree[node] = arr[start];
    }

    else
    {
        int mid = (start + end) / 2;

        // Left child
        build(arr, 2*node, start, mid);

        // Right child
        build(arr, 2*node+1, mid+1, end);

        // Store sum
        tree[node] = tree[2*node] + tree[2*node+1];
    }
}
    
// Update Value
void update(int node, int start, int end, int idx, int val)
{
    // Leaf node
    if(start == end)
    {
        tree[node] = val;
    }

    else
    {
        int mid = (start + end) / 2;

        if(idx <= mid)
        {
            update(2*node, start, mid, idx, val);
        }

        else
        {
            update(2*node+1, mid+1, end, idx, val);
        }

        // Update sum
        tree[node] = tree[2*node] + tree[2*node+1];
    }
}

// Range Sum Query
int query(int node, int start, int end, int l, int r)
{
    // No overlap
    if(r < start || l > end)
    {
        return 0;
    }

    // Complete overlap
    if(l <= start && end <= r)
    {
        return tree[node];
    }

    // Partial overlap
    int mid = (start + end) / 2;

    int leftSum = query(2*node, start, mid, l, r);

    int rightSum = query(2*node+1, mid+1, end, l, r);

    return leftSum + rightSum;
}

// Main Function
int main()
{
    int arr[] = {1, 2, 3, 4, 5};

    int n = 5;

    // Build Tree
    build(arr, 1, 0, n-1);

    // Print Sum
    printf("Sum from index 1 to 3 : ");

    printf("%d\n", query(1, 0, n-1, 1, 3));

    // Update index 2
    update(1, 0, n-1, 2, 10);

    // Print Sum after update
    printf("After Update : ");

    printf("%d\n", query(1, 0, n-1, 1, 3));

    return 0;
}