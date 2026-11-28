#include <iostream>
using namespace std;

// Shivam Kumar 555585
// BSCS-15-D

void maxHeapify(int arr[], int n, int i)
{
    int big = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    // check indexes against the current size first
    if (left < n && arr[left] > arr[big])
        big = left;
    if (right < n && arr[right] > arr[big])
        big = right;

    if (big != i)
    {
        // swap the two values
        int temp = arr[i];
        arr[i] = arr[big];
        arr[big] = temp;
        maxHeapify(arr, n, big);
    }
}

void buildMaxHeap(int arr[], int n)
{
    // start at the last non leaf node and go back to the root
    for (int i = n / 2 - 1; i >= 0; i--)
        maxHeapify(arr, n, i);
}

void printArray(int arr[], int n)
{
    // print the array
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
}

void drawTree(int arr[], int n)
{
    if (n == 0)
    {
        cout << "tree is empty" << endl;
        return;
    }
    int level = 0, start = 0, count = 1;
    while (start < n)
    {
        cout << "level " << level << " : ";
        for (int i = start; i < start + count && i < n; i++)
            cout << arr[i] << "  ";
        cout << endl;
        start = start + count;
        count = count * 2;
        level++;
    }
}

bool checkHeap(int arr[], int n)
{
    bool ok = true;
    // only non leaf nodes have children
    for (int i = 0; i < n / 2; i++)
    {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        cout << "parent " << arr[i] << " left " << arr[left];
        if (arr[i] < arr[left])
            ok = false;
        if (right < n)
        {
            cout << " right " << arr[right];
            if (arr[i] < arr[right])
                ok = false;
        }
        cout << endl;
    }
    return ok;
}

void testHeap(const char title[], int arr[], int n)
{
    cout << "---- " << title << " ----" << endl;
    cout << "before heap" << endl;
    printArray(arr, n);
    drawTree(arr, n);

    buildMaxHeap(arr, n);

    cout << "after heap" << endl;
    printArray(arr, n);
    drawTree(arr, n);

    if (checkHeap(arr, n))
        cout << "heap property holds" << endl;
    else
        cout << "heap property broken" << endl;
    cout << endl;
}

void main()
{
    int main1[7] = {35, 12, 43, 8, 51, 27, 19};
    int empty[1] = {0};
    int single[1] = {42};
    int repeat[6] = {7, 7, 3, 7, 3, 3};

    testHeap("given array", main1, 7);
    testHeap("empty array", empty, 0);
    testHeap("single element", single, 1);
    testHeap("repeated values", repeat, 6);
}
